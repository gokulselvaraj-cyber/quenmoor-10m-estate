      * ==================================================================
      * COPYBOOK : SHII058M - EMEA1INLAND SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHII058M.
           05  SHII-REC-TYPE        PIC X(2).
           05  SHII-SHIPMENT-NO           PIC X(12).
           05  SHII-INLAND-REF            PIC X(10).
           05  SHII-PORT-OF-LOADING       PIC X(5).
           05  SHII-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHII-STATUS-CODE           PIC X(3).
           05  SHII-TREATY-REF            PIC X(12).
           05  SHII-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHII-SURVEYOR-REF          PIC X(12).
           05  SHII-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHII-PERIL-CODE            PIC X(4).
           05  SHII-VESSEL-NAME           PIC X(40).
           05  SHII-LINE-COUNT            PIC S9(9) COMP.
           05  SHII-FILLER          PIC X(38).
