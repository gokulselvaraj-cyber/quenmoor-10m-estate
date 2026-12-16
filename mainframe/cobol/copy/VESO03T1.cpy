      * ==================================================================
      * COPYBOOK : VESO03T1 - GULF OFFSHORE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESO03T1.
           05  VESO-REC-TYPE        PIC X(2).
           05  VESO-VESSEL-NO             PIC X(12).
           05  VESO-OFFSHORE-REF          PIC X(10).
           05  VESO-CARGO-CLASS           PIC X(4).
           05  VESO-SURVEYOR-REF          PIC X(12).
           05  VESO-VOYAGE-REF            PIC X(16).
           05  VESO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESO-COUNTRY-CODE          PIC X(2).
           05  VESO-VESSEL-NAME           PIC X(40).
           05  VESO-LIEN-FLAG             PIC X.
           05  VESO-CANCELLED-FLAG        PIC X.
           05  VESO-REMARKS               PIC X(120).
           05  VESO-APPROVED-FLAG         PIC X.
           05  VESO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESO-FILLER          PIC X(29).
