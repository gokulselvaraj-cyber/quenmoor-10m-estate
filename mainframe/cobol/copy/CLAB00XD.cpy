      * ==================================================================
      * COPYBOOK : CLAB00XD - EMEA BROKER CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB00XD.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAIM-NO              PIC X(12).
           05  CLAB-BROKER-REF            PIC X(16).
           05  CLAB-EXPIRY-DATE           PIC 9(8).
           05  CLAB-EXPIRY-DATE-R REDEFINES CLAB-EXPIRY-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-CURRENCY-CODE         PIC X(3).
           05  CLAB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAB-QUANTITY              PIC S9(9) COMP.
           05  CLAB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAB-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAB-LIEN-FLAG             PIC X.
           05  CLAB-CONTACT-EMAIL         PIC X(80).
           05  CLAB-FILLER          PIC X(17).
