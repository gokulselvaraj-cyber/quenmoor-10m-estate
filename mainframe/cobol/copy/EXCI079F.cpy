      * ==================================================================
      * COPYBOOK : EXCI079F - IBERIA1INLAND EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI079F.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCESS-NO             PIC X(12).
           05  EXCI-INLAND-REF            PIC X(10).
           05  EXCI-CARGO-CLASS           PIC X(4).
           05  EXCI-SURVEYOR-REF          PIC X(12).
           05  EXCI-BROKER-REF            PIC X(14).
           05  EXCI-APPROVED-FLAG         PIC X.
           05  EXCI-STATUS-CODE           PIC X(3).
           05  EXCI-EFFECTIVE-DATE        PIC 9(8).
           05  EXCI-EFFECTIVE-DATE-R REDEFINES EXCI-EFFECTIVE-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-TREATY-REF            PIC X(12).
           05  EXCI-PERIL-CODE            PIC X(4).
           05  EXCI-PRIORITY              PIC S9(9) COMP.
           05  EXCI-LINE-COUNT            PIC S9(9) COMP.
           05  EXCI-VESSEL-NAME           PIC X(40).
           05  EXCI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCI-FILLER          PIC X(19).
