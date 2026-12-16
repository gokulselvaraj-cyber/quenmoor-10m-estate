      * ==================================================================
      * COPYBOOK : EXCM03VR - GULF MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM03VR.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCM-VESSEL-NAME           PIC X(40).
           05  EXCM-LINE-COUNT            PIC S9(9) COMP.
           05  EXCM-CANCELLED-FLAG        PIC X.
           05  EXCM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCM-APPROVED-FLAG         PIC X.
           05  EXCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCM-CARGO-CLASS           PIC X(4).
           05  EXCM-REMARKS               PIC X(120).
           05  EXCM-TREATY-REF            PIC X(12).
           05  EXCM-VOYAGE-REF            PIC X(16).
           05  EXCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-FILLER          PIC X(31).
