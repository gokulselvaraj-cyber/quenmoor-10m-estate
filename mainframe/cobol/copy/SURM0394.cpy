      * ==================================================================
      * COPYBOOK : SURM0394 - IBERIA MARINE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURM0394.
           05  SURM-REC-TYPE        PIC X(2).
           05  SURM-SURVEYOR-NO           PIC X(12).
           05  SURM-MARINE-REF            PIC X(10).
           05  SURM-CARGO-CLASS           PIC X(4).
           05  SURM-PRIORITY              PIC S9(9) COMP.
           05  SURM-PORT-OF-LOADING       PIC X(5).
           05  SURM-TREATY-REF            PIC X(12).
           05  SURM-VESSEL-NAME           PIC X(40).
           05  SURM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURM-PERIL-CODE            PIC X(4).
           05  SURM-SURVEYOR-REF          PIC X(12).
           05  SURM-CONTACT-EMAIL         PIC X(80).
           05  SURM-EXPIRY-DATE           PIC 9(8).
           05  SURM-EXPIRY-DATE-R REDEFINES SURM-EXPIRY-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURM-INSURED-NAME          PIC X(60).
           05  SURM-FILLER          PIC X(32).
