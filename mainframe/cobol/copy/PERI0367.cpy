      * ==================================================================
      * COPYBOOK : PERI0367 - IBERIA INLAND PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERI0367.
           05  PERI-REC-TYPE        PIC X(2).
           05  PERI-PERIL-NO              PIC X(12).
           05  PERI-INLAND-REF            PIC X(16).
           05  PERI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERI-CARGO-CLASS           PIC X(4).
           05  PERI-VOYAGE-REF            PIC X(16).
           05  PERI-CANCELLED-FLAG        PIC X.
           05  PERI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERI-STATUS-CODE           PIC X(3).
           05  PERI-PERIL-CODE            PIC X(4).
           05  PERI-PRIORITY              PIC S9(9) COMP.
           05  PERI-FILLER          PIC X(23).
