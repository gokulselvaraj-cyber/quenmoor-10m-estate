      * ==================================================================
      * COPYBOOK : INSP084A - GULF1PROJECT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP084A.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSPECTION-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(16).
           05  INSP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-TREATY-REF            PIC X(12).
           05  INSP-BROKER-REF            PIC X(14).
           05  INSP-SURVEYOR-REF          PIC X(12).
           05  INSP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSP-APPROVED-FLAG         PIC X.
           05  INSP-VESSEL-NAME           PIC X(40).
           05  INSP-EFFECTIVE-DATE        PIC 9(8).
           05  INSP-EFFECTIVE-DATE-R REDEFINES INSP-EFFECTIVE-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-PERIL-CODE            PIC X(4).
           05  INSP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSP-FILLER          PIC X(26).
