      * ==================================================================
      * COPYBOOK : ADJM02T2 - IBERIA MARINE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJM02T2.
           05  ADJM-REC-TYPE        PIC X(2).
           05  ADJM-ADJUSTER-NO           PIC X(12).
           05  ADJM-MARINE-REF            PIC X(16).
           05  ADJM-LIEN-FLAG             PIC X.
           05  ADJM-LINE-COUNT            PIC S9(9) COMP.
           05  ADJM-QUANTITY              PIC S9(9) COMP.
           05  ADJM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJM-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJM-BROKER-REF            PIC X(14).
           05  ADJM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJM-FILLER          PIC X(30).
