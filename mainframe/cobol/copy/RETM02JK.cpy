      * ==================================================================
      * COPYBOOK : RETM02JK - NORDIC MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM02JK.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(16).
           05  RETM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETM-CURRENCY-CODE         PIC X(3).
           05  RETM-CONTACT-EMAIL         PIC X(80).
           05  RETM-CARGO-CLASS           PIC X(4).
           05  RETM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETM-PORT-OF-LOADING       PIC X(5).
           05  RETM-TREATY-REF            PIC X(12).
           05  RETM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETM-FILLER          PIC X(24).
