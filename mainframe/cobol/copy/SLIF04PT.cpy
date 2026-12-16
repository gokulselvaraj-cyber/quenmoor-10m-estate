      * ==================================================================
      * COPYBOOK : SLIF04PT - LEVANT FLEET SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIF04PT.
           05  SLIF-REC-TYPE        PIC X(2).
           05  SLIF-SLIP-NO               PIC X(12).
           05  SLIF-FLEET-REF             PIC X(16).
           05  SLIF-SURVEYOR-REF          PIC X(12).
           05  SLIF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIF-TREATY-REF            PIC X(12).
           05  SLIF-CREATED-BY            PIC X(12).
           05  SLIF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIF-CONTACT-EMAIL         PIC X(80).
           05  SLIF-QUANTITY              PIC S9(9) COMP.
           05  SLIF-PORT-OF-LOADING       PIC X(5).
           05  SLIF-CREATED-TS            PIC X(26).
           05  SLIF-COUNTRY-CODE          PIC X(2).
           05  SLIF-FILLER          PIC X(33).
