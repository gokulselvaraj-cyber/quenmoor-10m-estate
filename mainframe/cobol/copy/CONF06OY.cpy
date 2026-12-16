      * ==================================================================
      * COPYBOOK : CONF06OY - NORDIC1FLEET CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF06OY.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONTAINER-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(10).
           05  CONF-UPDATED-TS            PIC X(26).
           05  CONF-CANCELLED-FLAG        PIC X.
           05  CONF-CONTACT-EMAIL         PIC X(80).
           05  CONF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONF-QUANTITY              PIC S9(9) COMP.
           05  CONF-CREATED-BY            PIC X(12).
           05  CONF-VOYAGE-REF            PIC X(16).
           05  CONF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONF-CURRENCY-CODE         PIC X(3).
           05  CONF-COUNTRY-CODE          PIC X(2).
           05  CONF-STATUS-CODE           PIC X(3).
           05  CONF-FILLER          PIC X(26).
