      * ==================================================================
      * COPYBOOK : TRES05DK - EMEA1STORAGE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRES05DK.
           05  TRES-REC-TYPE        PIC X(2).
           05  TRES-TREATY-NO             PIC X(12).
           05  TRES-STORAGE-REF           PIC X(12).
           05  TRES-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TRES-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TRES-EXPIRY-DATE           PIC 9(8).
           05  TRES-EXPIRY-DATE-R REDEFINES TRES-EXPIRY-DATE.
               10  TRES-YYYY  PIC 9(4).
               10  TRES-MM    PIC 99.
               10  TRES-DD    PIC 99.
           05  TRES-UPDATED-TS            PIC X(26).
           05  TRES-CARGO-CLASS           PIC X(4).
           05  TRES-QUANTITY              PIC S9(9) COMP.
           05  TRES-APPROVED-FLAG         PIC X.
           05  TRES-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TRES-TREATY-REF            PIC X(12).
           05  TRES-VESSEL-NAME           PIC X(40).
           05  TRES-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TRES-FILLER          PIC X(24).
