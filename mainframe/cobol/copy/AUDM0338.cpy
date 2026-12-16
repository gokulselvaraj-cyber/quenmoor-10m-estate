      * ==================================================================
      * COPYBOOK : AUDM0338 - IBERIA MARINE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDM0338.
           05  AUDM-REC-TYPE        PIC X(2).
           05  AUDM-AUDIT-NO              PIC X(12).
           05  AUDM-MARINE-REF            PIC X(16).
           05  AUDM-BROKER-REF            PIC X(14).
           05  AUDM-INSURED-NAME          PIC X(60).
           05  AUDM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDM-CONTACT-EMAIL         PIC X(80).
           05  AUDM-VESSEL-NAME           PIC X(40).
           05  AUDM-REMARKS               PIC X(120).
           05  AUDM-CARGO-CLASS           PIC X(4).
           05  AUDM-VOYAGE-REF            PIC X(16).
           05  AUDM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDM-FILLER          PIC X(36).
