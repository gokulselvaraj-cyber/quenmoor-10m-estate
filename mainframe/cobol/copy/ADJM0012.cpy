      * ==================================================================
      * COPYBOOK : ADJM0012 - MARINE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJM0012.
           05  ADJM-REC-TYPE        PIC X(2).
           05  ADJM-ADJUSTER-NO           PIC X(12).
           05  ADJM-MARINE-REF            PIC X(16).
           05  ADJM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJM-CREATED-TS            PIC X(26).
           05  ADJM-TREATY-REF            PIC X(12).
           05  ADJM-SURVEYOR-REF          PIC X(12).
           05  ADJM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJM-PRIORITY              PIC S9(9) COMP.
           05  ADJM-FILLER          PIC X(30).
