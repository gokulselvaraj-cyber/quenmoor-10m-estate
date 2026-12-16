      * ==================================================================
      * COPYBOOK : CESB05OV - APAC1BROKER CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESB05OV.
           05  CESB-REC-TYPE        PIC X(2).
           05  CESB-CESSION-NO            PIC X(12).
           05  CESB-BROKER-REF            PIC X(16).
           05  CESB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESB-VESSEL-NAME           PIC X(40).
           05  CESB-UPDATED-TS            PIC X(26).
           05  CESB-APPROVED-FLAG         PIC X.
           05  CESB-COUNTRY-CODE          PIC X(2).
           05  CESB-CREATED-BY            PIC X(12).
           05  CESB-PERIL-CODE            PIC X(4).
           05  CESB-SURVEYOR-REF          PIC X(12).
           05  CESB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESB-CARGO-CLASS           PIC X(4).
           05  CESB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESB-PORT-OF-LOADING       PIC X(5).
           05  CESB-FILLER          PIC X(23).
