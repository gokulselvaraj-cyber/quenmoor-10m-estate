      * ==================================================================
      * COPYBOOK : LIMB05X2 - APAC1BROKER LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMB05X2.
           05  LIMB-REC-TYPE        PIC X(2).
           05  LIMB-LIMIT-NO              PIC X(12).
           05  LIMB-BROKER-REF            PIC X(16).
           05  LIMB-CREATED-BY            PIC X(12).
           05  LIMB-APPROVED-FLAG         PIC X.
           05  LIMB-TREATY-REF            PIC X(12).
           05  LIMB-EXPIRY-DATE           PIC 9(8).
           05  LIMB-EXPIRY-DATE-R REDEFINES LIMB-EXPIRY-DATE.
               10  LIMB-YYYY  PIC 9(4).
               10  LIMB-MM    PIC 99.
               10  LIMB-DD    PIC 99.
           05  LIMB-CANCELLED-FLAG        PIC X.
           05  LIMB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMB-UPDATED-TS            PIC X(26).
           05  LIMB-LIEN-FLAG             PIC X.
           05  LIMB-VESSEL-NAME           PIC X(40).
           05  LIMB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMB-FILLER          PIC X(30).
