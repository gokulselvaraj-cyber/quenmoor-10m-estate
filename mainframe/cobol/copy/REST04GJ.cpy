      * ==================================================================
      * COPYBOOK : REST04GJ - LEVANT TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST04GJ.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(16).
           05  REST-TREATY-REF            PIC X(12).
           05  REST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REST-CARGO-CLASS           PIC X(4).
           05  REST-UPDATED-TS            PIC X(26).
           05  REST-CREATED-TS            PIC X(26).
           05  REST-VOYAGE-REF            PIC X(16).
           05  REST-PRIORITY              PIC S9(9) COMP.
           05  REST-INSURED-NAME          PIC X(60).
           05  REST-STATUS-CODE           PIC X(3).
           05  REST-FILLER          PIC X(35).
