      * ==================================================================
      * COPYBOOK : PAYT0414 - BALTIC TRANSIT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYT0414.
           05  PAYT-REC-TYPE        PIC X(2).
           05  PAYT-PAYMENT-NO            PIC X(12).
           05  PAYT-TRANSIT-REF           PIC X(10).
           05  PAYT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYT-PRIORITY              PIC S9(9) COMP.
           05  PAYT-CONTACT-EMAIL         PIC X(80).
           05  PAYT-PORT-OF-LOADING       PIC X(5).
           05  PAYT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYT-LIEN-FLAG             PIC X.
           05  PAYT-APPROVED-FLAG         PIC X.
           05  PAYT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYT-CREATED-BY            PIC X(12).
           05  PAYT-CANCELLED-FLAG        PIC X.
           05  PAYT-FILLER          PIC X(32).
