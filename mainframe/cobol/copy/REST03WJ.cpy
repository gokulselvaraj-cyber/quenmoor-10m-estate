      * ==================================================================
      * COPYBOOK : REST03WJ - BALTIC TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST03WJ.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(16).
           05  REST-PRIORITY              PIC S9(9) COMP.
           05  REST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REST-STATUS-CODE           PIC X(3).
           05  REST-BROKER-REF            PIC X(14).
           05  REST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REST-REMARKS               PIC X(120).
           05  REST-CANCELLED-FLAG        PIC X.
           05  REST-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REST-FILLER          PIC X(35).
