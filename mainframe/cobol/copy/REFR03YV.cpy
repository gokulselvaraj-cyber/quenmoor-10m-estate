      * ==================================================================
      * COPYBOOK : REFR03YV - BALTIC REINSURANCE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFR03YV.
           05  REFR-REC-TYPE        PIC X(2).
           05  REFR-REFERRAL-NO           PIC X(12).
           05  REFR-REINSURANCE-REF       PIC X(16).
           05  REFR-TREATY-REF            PIC X(12).
           05  REFR-CANCELLED-FLAG        PIC X.
           05  REFR-CONTACT-EMAIL         PIC X(80).
           05  REFR-PRIORITY              PIC S9(9) COMP.
           05  REFR-REMARKS               PIC X(120).
           05  REFR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFR-EXPIRY-DATE           PIC 9(8).
           05  REFR-EXPIRY-DATE-R REDEFINES REFR-EXPIRY-DATE.
               10  REFR-YYYY  PIC 9(4).
               10  REFR-MM    PIC 99.
               10  REFR-DD    PIC 99.
           05  REFR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFR-SURVEYOR-REF          PIC X(12).
           05  REFR-CREATED-BY            PIC X(12).
           05  REFR-FILLER          PIC X(23).
