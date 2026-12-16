      * ==================================================================
      * COPYBOOK : POLF024O - AMER FLEET POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLF024O.
           05  POLF-REC-TYPE        PIC X(2).
           05  POLF-POLICY-NO             PIC X(12).
           05  POLF-FLEET-REF             PIC X(12).
           05  POLF-PORT-OF-DISCHARGE     PIC X(5).
           05  POLF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLF-CARGO-CLASS           PIC X(4).
           05  POLF-COUNTRY-CODE          PIC X(2).
           05  POLF-CONTACT-EMAIL         PIC X(80).
           05  POLF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLF-TREATY-REF            PIC X(12).
           05  POLF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLF-UPDATED-TS            PIC X(26).
           05  POLF-SURVEYOR-REF          PIC X(12).
           05  POLF-REMARKS               PIC X(120).
           05  POLF-FILLER          PIC X(16).
