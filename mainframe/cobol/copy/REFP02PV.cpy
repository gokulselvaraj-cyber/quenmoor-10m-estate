      * ==================================================================
      * COPYBOOK : REFP02PV - NORDIC PROJECT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFP02PV.
           05  REFP-REC-TYPE        PIC X(2).
           05  REFP-REFERRAL-NO           PIC X(12).
           05  REFP-PROJECT-REF           PIC X(10).
           05  REFP-PORT-OF-DISCHARGE     PIC X(5).
           05  REFP-SURVEYOR-REF          PIC X(12).
           05  REFP-STATUS-CODE           PIC X(3).
           05  REFP-PORT-OF-LOADING       PIC X(5).
           05  REFP-VOYAGE-REF            PIC X(16).
           05  REFP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFP-UPDATED-TS            PIC X(26).
           05  REFP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFP-EXPIRY-DATE           PIC 9(8).
           05  REFP-EXPIRY-DATE-R REDEFINES REFP-EXPIRY-DATE.
               10  REFP-YYYY  PIC 9(4).
               10  REFP-MM    PIC 99.
               10  REFP-DD    PIC 99.
           05  REFP-INSURED-NAME          PIC X(60).
           05  REFP-CREATED-TS            PIC X(26).
           05  REFP-FILLER          PIC X(35).
