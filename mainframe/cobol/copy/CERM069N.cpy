      * ==================================================================
      * COPYBOOK : CERM069N - AMER1MARINE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERM069N.
           05  CERM-REC-TYPE        PIC X(2).
           05  CERM-CERTIFICATE-NO        PIC X(12).
           05  CERM-MARINE-REF            PIC X(12).
           05  CERM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERM-PRIORITY              PIC S9(9) COMP.
           05  CERM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERM-APPROVED-FLAG         PIC X.
           05  CERM-LINE-COUNT            PIC S9(9) COMP.
           05  CERM-VOYAGE-REF            PIC X(16).
           05  CERM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERM-FILLER          PIC X(27).
