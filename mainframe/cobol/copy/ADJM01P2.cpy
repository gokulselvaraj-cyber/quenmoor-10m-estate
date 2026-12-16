      * ==================================================================
      * COPYBOOK : ADJM01P2 - AMER MARINE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJM01P2.
           05  ADJM-REC-TYPE        PIC X(2).
           05  ADJM-ADJUSTER-NO           PIC X(12).
           05  ADJM-MARINE-REF            PIC X(12).
           05  ADJM-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJM-PRIORITY              PIC S9(9) COMP.
           05  ADJM-REMARKS               PIC X(120).
           05  ADJM-QUANTITY              PIC S9(9) COMP.
           05  ADJM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJM-TREATY-REF            PIC X(12).
           05  ADJM-COUNTRY-CODE          PIC X(2).
           05  ADJM-CREATED-TS            PIC X(26).
           05  ADJM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJM-SURVEYOR-REF          PIC X(12).
           05  ADJM-CONTACT-EMAIL         PIC X(80).
           05  ADJM-FILLER          PIC X(30).
