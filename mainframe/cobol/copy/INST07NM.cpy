      * ==================================================================
      * COPYBOOK : INST07NM - IBERIA1TRANSIT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST07NM.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSPECTION-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(10).
           05  INST-PERIL-CODE            PIC X(4).
           05  INST-EXPIRY-DATE           PIC 9(8).
           05  INST-EXPIRY-DATE-R REDEFINES INST-EXPIRY-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-APPROVED-FLAG         PIC X.
           05  INST-SURVEYOR-REF          PIC X(12).
           05  INST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-CREATED-BY            PIC X(12).
           05  INST-STATUS-CODE           PIC X(3).
           05  INST-TREATY-REF            PIC X(12).
           05  INST-VOYAGE-REF            PIC X(16).
           05  INST-FILLER          PIC X(26).
