      * ==================================================================
      * COPYBOOK : SLIS027T - AMER STORAGE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIS027T.
           05  SLIS-REC-TYPE        PIC X(2).
           05  SLIS-SLIP-NO               PIC X(12).
           05  SLIS-STORAGE-REF           PIC X(16).
           05  SLIS-SETTLEMENT-DATE       PIC 9(8).
           05  SLIS-SETTLEMENT-DATE-R REDEFINES SLIS-SETTLEMENT-DATE.
               10  SLIS-YYYY  PIC 9(4).
               10  SLIS-MM    PIC 99.
               10  SLIS-DD    PIC 99.
           05  SLIS-PRIORITY              PIC S9(9) COMP.
           05  SLIS-PORT-OF-LOADING       PIC X(5).
           05  SLIS-BROKER-REF            PIC X(14).
           05  SLIS-APPROVED-FLAG         PIC X.
           05  SLIS-VESSEL-NAME           PIC X(40).
           05  SLIS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIS-QUANTITY              PIC S9(9) COMP.
           05  SLIS-SURVEYOR-REF          PIC X(12).
           05  SLIS-CREATED-BY            PIC X(12).
           05  SLIS-CANCELLED-FLAG        PIC X.
           05  SLIS-VOYAGE-REF            PIC X(16).
           05  SLIS-FILLER          PIC X(33).
