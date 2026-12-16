      * ==================================================================
      * COPYBOOK : LIMB0492 - BALTIC BROKER LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMB0492.
           05  LIMB-REC-TYPE        PIC X(2).
           05  LIMB-LIMIT-NO              PIC X(12).
           05  LIMB-BROKER-REF            PIC X(16).
           05  LIMB-PORT-OF-LOADING       PIC X(5).
           05  LIMB-PRIORITY              PIC S9(9) COMP.
           05  LIMB-APPROVED-FLAG         PIC X.
           05  LIMB-VOYAGE-REF            PIC X(16).
           05  LIMB-CARGO-CLASS           PIC X(4).
           05  LIMB-EXPIRY-DATE           PIC 9(8).
           05  LIMB-EXPIRY-DATE-R REDEFINES LIMB-EXPIRY-DATE.
               10  LIMB-YYYY  PIC 9(4).
               10  LIMB-MM    PIC 99.
               10  LIMB-DD    PIC 99.
           05  LIMB-CONTACT-EMAIL         PIC X(80).
           05  LIMB-FILLER          PIC X(30).
