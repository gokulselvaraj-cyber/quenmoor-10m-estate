      * ==================================================================
      * COPYBOOK : RETF03GW - GULF FLEET RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETF03GW.
           05  RETF-REC-TYPE        PIC X(2).
           05  RETF-RETROCESSION-NO       PIC X(12).
           05  RETF-FLEET-REF             PIC X(12).
           05  RETF-BROKER-REF            PIC X(14).
           05  RETF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETF-VESSEL-NAME           PIC X(40).
           05  RETF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETF-LINE-COUNT            PIC S9(9) COMP.
           05  RETF-CANCELLED-FLAG        PIC X.
           05  RETF-QUANTITY              PIC S9(9) COMP.
           05  RETF-PRIORITY              PIC S9(9) COMP.
           05  RETF-FILLER          PIC X(24).
