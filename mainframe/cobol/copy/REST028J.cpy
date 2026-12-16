      * ==================================================================
      * COPYBOOK : REST028J - NORDIC TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST028J.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(12).
           05  REST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REST-REMARKS               PIC X(120).
           05  REST-PORT-OF-DISCHARGE     PIC X(5).
           05  REST-SURVEYOR-REF          PIC X(12).
           05  REST-PERIL-CODE            PIC X(4).
           05  REST-TREATY-REF            PIC X(12).
           05  REST-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REST-CREATED-BY            PIC X(12).
           05  REST-FILLER          PIC X(35).
