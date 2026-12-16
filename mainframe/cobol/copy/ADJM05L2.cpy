      * ==================================================================
      * COPYBOOK : ADJM05L2 - APAC1MARINE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJM05L2.
           05  ADJM-REC-TYPE        PIC X(2).
           05  ADJM-ADJUSTER-NO           PIC X(12).
           05  ADJM-MARINE-REF            PIC X(16).
           05  ADJM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJM-CANCELLED-FLAG        PIC X.
           05  ADJM-CREATED-TS            PIC X(26).
           05  ADJM-COUNTRY-CODE          PIC X(2).
           05  ADJM-CURRENCY-CODE         PIC X(3).
           05  ADJM-LINE-COUNT            PIC S9(9) COMP.
           05  ADJM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJM-VOYAGE-REF            PIC X(16).
           05  ADJM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJM-INSURED-NAME          PIC X(60).
           05  ADJM-UPDATED-TS            PIC X(26).
           05  ADJM-SURVEYOR-REF          PIC X(12).
           05  ADJM-FILLER          PIC X(30).
