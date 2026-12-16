      * ==================================================================
      * COPYBOOK : ADJM03D2 - GULF MARINE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJM03D2.
           05  ADJM-REC-TYPE        PIC X(2).
           05  ADJM-ADJUSTER-NO           PIC X(12).
           05  ADJM-MARINE-REF            PIC X(12).
           05  ADJM-INSURED-NAME          PIC X(60).
           05  ADJM-CONTACT-EMAIL         PIC X(80).
           05  ADJM-BROKER-REF            PIC X(14).
           05  ADJM-UPDATED-TS            PIC X(26).
           05  ADJM-PRIORITY              PIC S9(9) COMP.
           05  ADJM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJM-SURVEYOR-REF          PIC X(12).
           05  ADJM-CANCELLED-FLAG        PIC X.
           05  ADJM-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJM-FILLER          PIC X(30).
