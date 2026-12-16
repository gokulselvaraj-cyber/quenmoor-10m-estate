      * ==================================================================
      * COPYBOOK : CANT07UU - GULF1TRANSIT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANT07UU.
           05  CANT-REC-TYPE        PIC X(2).
           05  CANT-CANCELLATION-NO       PIC X(12).
           05  CANT-TRANSIT-REF           PIC X(10).
           05  CANT-TREATY-REF            PIC X(12).
           05  CANT-REMARKS               PIC X(120).
           05  CANT-INSURED-NAME          PIC X(60).
           05  CANT-LIEN-FLAG             PIC X.
           05  CANT-CANCELLED-FLAG        PIC X.
           05  CANT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANT-PORT-OF-LOADING       PIC X(5).
           05  CANT-COUNTRY-CODE          PIC X(2).
           05  CANT-SURVEYOR-REF          PIC X(12).
           05  CANT-CONTACT-EMAIL         PIC X(80).
           05  CANT-FILLER          PIC X(22).
