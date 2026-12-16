      * ==================================================================
      * COPYBOOK : LINI024I - AMER INLAND LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINI024I.
           05  LINI-REC-TYPE        PIC X(2).
           05  LINI-LINESLIP-NO           PIC X(12).
           05  LINI-INLAND-REF            PIC X(12).
           05  LINI-CREATED-BY            PIC X(12).
           05  LINI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINI-PRIORITY              PIC S9(9) COMP.
           05  LINI-BROKER-REF            PIC X(14).
           05  LINI-APPROVED-FLAG         PIC X.
           05  LINI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINI-STATUS-CODE           PIC X(3).
           05  LINI-COUNTRY-CODE          PIC X(2).
           05  LINI-VESSEL-NAME           PIC X(40).
           05  LINI-SETTLEMENT-DATE       PIC 9(8).
           05  LINI-SETTLEMENT-DATE-R REDEFINES LINI-SETTLEMENT-DATE.
               10  LINI-YYYY  PIC 9(4).
               10  LINI-MM    PIC 99.
               10  LINI-DD    PIC 99.
           05  LINI-FILLER          PIC X(34).
