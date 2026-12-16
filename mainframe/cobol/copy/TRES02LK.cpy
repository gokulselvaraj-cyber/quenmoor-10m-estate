      * ==================================================================
      * COPYBOOK : TRES02LK - NORDIC STORAGE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRES02LK.
           05  TRES-REC-TYPE        PIC X(2).
           05  TRES-TREATY-NO             PIC X(12).
           05  TRES-STORAGE-REF           PIC X(12).
           05  TRES-BROKER-REF            PIC X(14).
           05  TRES-APPROVED-FLAG         PIC X.
           05  TRES-PRIORITY              PIC S9(9) COMP.
           05  TRES-CREATED-BY            PIC X(12).
           05  TRES-SETTLEMENT-DATE       PIC 9(8).
           05  TRES-SETTLEMENT-DATE-R REDEFINES TRES-SETTLEMENT-DATE.
               10  TRES-YYYY  PIC 9(4).
               10  TRES-MM    PIC 99.
               10  TRES-DD    PIC 99.
           05  TRES-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TRES-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TRES-FILLER          PIC X(24).
