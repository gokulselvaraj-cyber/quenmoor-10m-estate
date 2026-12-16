      * ==================================================================
      * COPYBOOK : RETM06FK - AMER1MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM06FK.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(12).
           05  RETM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETM-SURVEYOR-REF          PIC X(12).
           05  RETM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETM-LINE-COUNT            PIC S9(9) COMP.
           05  RETM-PORT-OF-DISCHARGE     PIC X(5).
           05  RETM-STATUS-CODE           PIC X(3).
           05  RETM-VESSEL-NAME           PIC X(40).
           05  RETM-FILLER          PIC X(24).
