      * ==================================================================
      * COPYBOOK : INSM05RA - APAC1MARINE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM05RA.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSPECTION-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(16).
           05  INSM-TREATY-REF            PIC X(12).
           05  INSM-CONTACT-EMAIL         PIC X(80).
           05  INSM-QUANTITY              PIC S9(9) COMP.
           05  INSM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSM-UPDATED-TS            PIC X(26).
           05  INSM-BROKER-REF            PIC X(14).
           05  INSM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSM-VOYAGE-REF            PIC X(16).
           05  INSM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSM-CARGO-CLASS           PIC X(4).
           05  INSM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSM-FILLER          PIC X(38).
