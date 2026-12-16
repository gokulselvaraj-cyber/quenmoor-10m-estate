      * ==================================================================
      * COPYBOOK : EXCP03K1 - GULF PROJECT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP03K1.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCLUSION-NO          PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(10).
           05  EXCP-QUANTITY              PIC S9(9) COMP.
           05  EXCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCP-BROKER-REF            PIC X(14).
           05  EXCP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCP-TREATY-REF            PIC X(12).
           05  EXCP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCP-EXPIRY-DATE           PIC 9(8).
           05  EXCP-EXPIRY-DATE-R REDEFINES EXCP-EXPIRY-DATE.
               10  EXCP-YYYY  PIC 9(4).
               10  EXCP-MM    PIC 99.
               10  EXCP-DD    PIC 99.
           05  EXCP-LIEN-FLAG             PIC X.
           05  EXCP-FILLER          PIC X(17).
