      * ==================================================================
      * COPYBOOK : CONH0030 - HULL CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH0030.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONDITION-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(10).
           05  CONH-LINE-COUNT            PIC S9(9) COMP.
           05  CONH-STATUS-CODE           PIC X(3).
           05  CONH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONH-TREATY-REF            PIC X(12).
           05  CONH-LIEN-FLAG             PIC X.
           05  CONH-QUANTITY              PIC S9(9) COMP.
           05  CONH-SURVEYOR-REF          PIC X(12).
           05  CONH-CANCELLED-FLAG        PIC X.
           05  CONH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONH-FILLER          PIC X(28).
