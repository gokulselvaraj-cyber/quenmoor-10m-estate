      * ==================================================================
      * COPYBOOK : INCB072D - NORDIC1BROKER INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCB072D.
           05  INCB-REC-TYPE        PIC X(2).
           05  INCB-INCIDENT-NO           PIC X(12).
           05  INCB-BROKER-REF            PIC X(16).
           05  INCB-CURRENCY-CODE         PIC X(3).
           05  INCB-VOYAGE-REF            PIC X(16).
           05  INCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCB-CREATED-BY            PIC X(12).
           05  INCB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCB-LIEN-FLAG             PIC X.
           05  INCB-COUNTRY-CODE          PIC X(2).
           05  INCB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCB-CONTACT-EMAIL         PIC X(80).
           05  INCB-VESSEL-NAME           PIC X(40).
           05  INCB-FILLER          PIC X(29).
