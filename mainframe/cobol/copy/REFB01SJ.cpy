      * ==================================================================
      * COPYBOOK : REFB01SJ - AMER BROKER REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFB01SJ.
           05  REFB-REC-TYPE        PIC X(2).
           05  REFB-REFERRAL-NO           PIC X(12).
           05  REFB-BROKER-REF            PIC X(12).
           05  REFB-EXPIRY-DATE           PIC 9(8).
           05  REFB-EXPIRY-DATE-R REDEFINES REFB-EXPIRY-DATE.
               10  REFB-YYYY  PIC 9(4).
               10  REFB-MM    PIC 99.
               10  REFB-DD    PIC 99.
           05  REFB-APPROVED-FLAG         PIC X.
           05  REFB-PERIL-CODE            PIC X(4).
           05  REFB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFB-VOYAGE-REF            PIC X(16).
           05  REFB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFB-CANCELLED-FLAG        PIC X.
           05  REFB-COUNTRY-CODE          PIC X(2).
           05  REFB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFB-VESSEL-NAME           PIC X(40).
           05  REFB-EFFECTIVE-DATE        PIC 9(8).
           05  REFB-EFFECTIVE-DATE-R REDEFINES REFB-EFFECTIVE-DATE.
               10  REFB-YYYY  PIC 9(4).
               10  REFB-MM    PIC 99.
               10  REFB-DD    PIC 99.
           05  REFB-STATUS-CODE           PIC X(3).
           05  REFB-FILLER          PIC X(35).
