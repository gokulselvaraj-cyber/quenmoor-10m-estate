      * ==================================================================
      * COPYBOOK : REFR06QV - NORDIC1REINSURANCE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFR06QV.
           05  REFR-REC-TYPE        PIC X(2).
           05  REFR-REFERRAL-NO           PIC X(12).
           05  REFR-REINSURANCE-REF       PIC X(12).
           05  REFR-PORT-OF-DISCHARGE     PIC X(5).
           05  REFR-CONTACT-EMAIL         PIC X(80).
           05  REFR-PRIORITY              PIC S9(9) COMP.
           05  REFR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFR-EXPIRY-DATE           PIC 9(8).
           05  REFR-EXPIRY-DATE-R REDEFINES REFR-EXPIRY-DATE.
               10  REFR-YYYY  PIC 9(4).
               10  REFR-MM    PIC 99.
               10  REFR-DD    PIC 99.
           05  REFR-REMARKS               PIC X(120).
           05  REFR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFR-STATUS-CODE           PIC X(3).
           05  REFR-VESSEL-NAME           PIC X(40).
           05  REFR-PERIL-CODE            PIC X(4).
           05  REFR-FILLER          PIC X(23).
