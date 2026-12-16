      * ==================================================================
      * COPYBOOK : MANH003N - HULL MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANH003N.
           05  MANH-REC-TYPE        PIC X(2).
           05  MANH-MANIFEST-NO           PIC X(12).
           05  MANH-HULL-REF              PIC X(12).
           05  MANH-STATUS-CODE           PIC X(3).
           05  MANH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANH-QUANTITY              PIC S9(9) COMP.
           05  MANH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANH-CANCELLED-FLAG        PIC X.
           05  MANH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANH-LINE-COUNT            PIC S9(9) COMP.
           05  MANH-INSURED-NAME          PIC X(60).
           05  MANH-FILLER          PIC X(27).
