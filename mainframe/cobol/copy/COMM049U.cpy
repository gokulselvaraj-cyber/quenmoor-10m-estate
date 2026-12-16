      * ==================================================================
      * COPYBOOK : COMM049U - BALTIC MARINE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMM049U.
           05  COMM-REC-TYPE        PIC X(2).
           05  COMM-COMMISSION-NO         PIC X(12).
           05  COMM-MARINE-REF            PIC X(12).
           05  COMM-VESSEL-NAME           PIC X(40).
           05  COMM-LINE-COUNT            PIC S9(9) COMP.
           05  COMM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMM-QUANTITY              PIC S9(9) COMP.
           05  COMM-PRIORITY              PIC S9(9) COMP.
           05  COMM-CURRENCY-CODE         PIC X(3).
           05  COMM-COUNTRY-CODE          PIC X(2).
           05  COMM-CARGO-CLASS           PIC X(4).
           05  COMM-VOYAGE-REF            PIC X(16).
           05  COMM-CANCELLED-FLAG        PIC X.
           05  COMM-FILLER          PIC X(34).
