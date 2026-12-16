      * ==================================================================
      * COPYBOOK : MANM00PB - EMEA MARINE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANM00PB.
           05  MANM-REC-TYPE        PIC X(2).
           05  MANM-MANIFEST-NO           PIC X(12).
           05  MANM-MARINE-REF            PIC X(16).
           05  MANM-COUNTRY-CODE          PIC X(2).
           05  MANM-CONTACT-EMAIL         PIC X(80).
           05  MANM-CREATED-TS            PIC X(26).
           05  MANM-QUANTITY              PIC S9(9) COMP.
           05  MANM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANM-REMARKS               PIC X(120).
           05  MANM-VOYAGE-REF            PIC X(16).
           05  MANM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANM-FILLER          PIC X(39).
