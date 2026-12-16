      * ==================================================================
      * COPYBOOK : VESR0341 - IBERIA REINSURANCE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESR0341.
           05  VESR-REC-TYPE        PIC X(2).
           05  VESR-VESSEL-NO             PIC X(12).
           05  VESR-REINSURANCE-REF       PIC X(10).
           05  VESR-UPDATED-TS            PIC X(26).
           05  VESR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESR-LINE-COUNT            PIC S9(9) COMP.
           05  VESR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESR-CONTACT-EMAIL         PIC X(80).
           05  VESR-LIEN-FLAG             PIC X.
           05  VESR-TREATY-REF            PIC X(12).
           05  VESR-SURVEYOR-REF          PIC X(12).
           05  VESR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESR-FILLER          PIC X(17).
