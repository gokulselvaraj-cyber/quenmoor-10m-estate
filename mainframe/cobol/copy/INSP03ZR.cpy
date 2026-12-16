      * ==================================================================
      * COPYBOOK : INSP03ZR - BALTIC PROJECT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP03ZR.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSURED-NO            PIC X(12).
           05  INSP-PROJECT-REF           PIC X(16).
           05  INSP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSP-CANCELLED-FLAG        PIC X.
           05  INSP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSP-COUNTRY-CODE          PIC X(2).
           05  INSP-APPROVED-FLAG         PIC X.
           05  INSP-LIEN-FLAG             PIC X.
           05  INSP-EXPIRY-DATE           PIC 9(8).
           05  INSP-EXPIRY-DATE-R REDEFINES INSP-EXPIRY-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-SETTLEMENT-DATE       PIC 9(8).
           05  INSP-SETTLEMENT-DATE-R REDEFINES INSP-SETTLEMENT-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-CARGO-CLASS           PIC X(4).
           05  INSP-PORT-OF-LOADING       PIC X(5).
           05  INSP-BROKER-REF            PIC X(14).
           05  INSP-SURVEYOR-REF          PIC X(12).
           05  INSP-FILLER          PIC X(31).
