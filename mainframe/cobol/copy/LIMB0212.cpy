      * ==================================================================
      * COPYBOOK : LIMB0212 - AMER BROKER LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMB0212.
           05  LIMB-REC-TYPE        PIC X(2).
           05  LIMB-LIMIT-NO              PIC X(12).
           05  LIMB-BROKER-REF            PIC X(16).
           05  LIMB-CONTACT-EMAIL         PIC X(80).
           05  LIMB-VOYAGE-REF            PIC X(16).
           05  LIMB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMB-VESSEL-NAME           PIC X(40).
           05  LIMB-QUANTITY              PIC S9(9) COMP.
           05  LIMB-COUNTRY-CODE          PIC X(2).
           05  LIMB-SETTLEMENT-DATE       PIC 9(8).
           05  LIMB-SETTLEMENT-DATE-R REDEFINES LIMB-SETTLEMENT-DATE.
               10  LIMB-YYYY  PIC 9(4).
               10  LIMB-MM    PIC 99.
               10  LIMB-DD    PIC 99.
           05  LIMB-CANCELLED-FLAG        PIC X.
           05  LIMB-FILLER          PIC X(30).
