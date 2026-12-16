      * ==================================================================
      * COPYBOOK : RETP024K - AMER PROJECT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETP024K.
           05  RETP-REC-TYPE        PIC X(2).
           05  RETP-RETROCESSION-NO       PIC X(12).
           05  RETP-PROJECT-REF           PIC X(16).
           05  RETP-EXPIRY-DATE           PIC 9(8).
           05  RETP-EXPIRY-DATE-R REDEFINES RETP-EXPIRY-DATE.
               10  RETP-YYYY  PIC 9(4).
               10  RETP-MM    PIC 99.
               10  RETP-DD    PIC 99.
           05  RETP-COUNTRY-CODE          PIC X(2).
           05  RETP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETP-LIEN-FLAG             PIC X.
           05  RETP-VESSEL-NAME           PIC X(40).
           05  RETP-VOYAGE-REF            PIC X(16).
           05  RETP-CREATED-BY            PIC X(12).
           05  RETP-BROKER-REF            PIC X(14).
           05  RETP-FILLER          PIC X(36).
