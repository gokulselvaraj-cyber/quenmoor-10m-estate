      * ==================================================================
      * COPYBOOK : LIMB0712 - NORDIC1BROKER LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMB0712.
           05  LIMB-REC-TYPE        PIC X(2).
           05  LIMB-LIMIT-NO              PIC X(12).
           05  LIMB-BROKER-REF            PIC X(16).
           05  LIMB-VOYAGE-REF            PIC X(16).
           05  LIMB-REMARKS               PIC X(120).
           05  LIMB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMB-CURRENCY-CODE         PIC X(3).
           05  LIMB-CONTACT-EMAIL         PIC X(80).
           05  LIMB-PERIL-CODE            PIC X(4).
           05  LIMB-QUANTITY              PIC S9(9) COMP.
           05  LIMB-PORT-OF-LOADING       PIC X(5).
           05  LIMB-COUNTRY-CODE          PIC X(2).
           05  LIMB-FILLER          PIC X(30).
