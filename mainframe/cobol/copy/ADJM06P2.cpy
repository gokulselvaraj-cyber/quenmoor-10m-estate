      * ==================================================================
      * COPYBOOK : ADJM06P2 - NORDIC1MARINE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJM06P2.
           05  ADJM-REC-TYPE        PIC X(2).
           05  ADJM-ADJUSTER-NO           PIC X(12).
           05  ADJM-MARINE-REF            PIC X(12).
           05  ADJM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJM-SURVEYOR-REF          PIC X(12).
           05  ADJM-APPROVED-FLAG         PIC X.
           05  ADJM-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJM-PORT-OF-LOADING       PIC X(5).
           05  ADJM-STATUS-CODE           PIC X(3).
           05  ADJM-PERIL-CODE            PIC X(4).
           05  ADJM-FILLER          PIC X(30).
