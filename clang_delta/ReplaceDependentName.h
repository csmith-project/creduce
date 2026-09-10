//===----------------------------------------------------------------------===//
//
// Copyright (c) 2012, 2013 The University of Utah
// All rights reserved.
//
// This file is distributed under the University of Illinois Open Source
// License.  See the file COPYING for details.
//
//===----------------------------------------------------------------------===//

#ifndef REPLACE_DEPENDENT_NAME_H
#define REPLACE_DEPENDENT_NAME_H

#include <string>
#include "clang/Basic/SourceLocation.h"
#include "Transformation.h"

namespace clang {
  class DeclGroupRef;
  class ASTContext;
  class DependentNameTypeLoc;
#if LLVM_VERSION_MAJOR < 22
  class ElaboratedTypeLoc;
#endif
}

class ReplaceDependentNameCollectionVisitor;

class ReplaceDependentName : public Transformation {
friend class ReplaceDependentNameCollectionVisitor;

public:
  ReplaceDependentName(const char *TransName, const char *Desc)
    : Transformation(TransName, Desc),
      CollectionVisitor(NULL),
      TheTyName(""),
      NeedTypenameKeyword(false)
  {}

  ~ReplaceDependentName();

private:

  virtual void Initialize(clang::ASTContext &context);

  virtual void HandleTranslationUnit(clang::ASTContext &Ctx);

  void handleOneDependentNameTypeLoc(const clang::DependentNameTypeLoc &TLoc);

#if LLVM_VERSION_MAJOR < 22
  void handleOneElaboratedTypeLoc(const clang::ElaboratedTypeLoc &TLoc);
#endif

  void rewriteDependentName();

#if LLVM_VERSION_MAJOR < 22
  clang::SourceLocation getElaboratedTypeLocBegin(
    const clang::ElaboratedTypeLoc &TLoc);
#endif

  ReplaceDependentNameCollectionVisitor *CollectionVisitor;

  std::string TheTyName;

  bool NeedTypenameKeyword;

  clang::SourceLocation TheLocBegin;

  clang::SourceLocation TheNameLocEnd;

  // Unimplemented
  ReplaceDependentName();

  ReplaceDependentName(const ReplaceDependentName &);

  void operator=(const ReplaceDependentName &);
};

#endif

