      * ==================================================================
      * COPYBOOK : CURP07C3 - IBERIA1PROJECT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURP07C3.
           05  CURP-REC-TYPE        PIC X(2).
           05  CURP-CURRENCY-NO           PIC X(12).
           05  CURP-PROJECT-REF           PIC X(12).
           05  CURP-STATUS-CODE           PIC X(3).
           05  CURP-BROKER-REF            PIC X(14).
           05  CURP-TREATY-REF            PIC X(12).
           05  CURP-CANCELLED-FLAG        PIC X.
           05  CURP-COUNTRY-CODE          PIC X(2).
           05  CURP-PORT-OF-DISCHARGE     PIC X(5).
           05  CURP-VOYAGE-REF            PIC X(16).
           05  CURP-FILLER          PIC X(19).
