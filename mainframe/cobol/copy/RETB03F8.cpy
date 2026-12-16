      * ==================================================================
      * COPYBOOK : RETB03F8 - GULF BROKER RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETB03F8.
           05  RETB-REC-TYPE        PIC X(2).
           05  RETB-RETROCESSION-NO       PIC X(12).
           05  RETB-BROKER-REF            PIC X(16).
           05  RETB-SURVEYOR-REF          PIC X(12).
           05  RETB-COUNTRY-CODE          PIC X(2).
           05  RETB-LIEN-FLAG             PIC X.
           05  RETB-PORT-OF-DISCHARGE     PIC X(5).
           05  RETB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETB-CONTACT-EMAIL         PIC X(80).
           05  RETB-PRIORITY              PIC S9(9) COMP.
           05  RETB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETB-CREATED-BY            PIC X(12).
           05  RETB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETB-FILLER          PIC X(36).
