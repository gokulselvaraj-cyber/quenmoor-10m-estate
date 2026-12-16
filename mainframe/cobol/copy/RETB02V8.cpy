      * ==================================================================
      * COPYBOOK : RETB02V8 - IBERIA BROKER RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETB02V8.
           05  RETB-REC-TYPE        PIC X(2).
           05  RETB-RETROCESSION-NO       PIC X(12).
           05  RETB-BROKER-REF            PIC X(12).
           05  RETB-STATUS-CODE           PIC X(3).
           05  RETB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETB-PORT-OF-DISCHARGE     PIC X(5).
           05  RETB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETB-SURVEYOR-REF          PIC X(12).
           05  RETB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETB-LIEN-FLAG             PIC X.
           05  RETB-VESSEL-NAME           PIC X(40).
           05  RETB-CANCELLED-FLAG        PIC X.
           05  RETB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETB-FILLER          PIC X(36).
