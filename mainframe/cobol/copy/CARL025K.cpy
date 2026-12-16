      * ==================================================================
      * COPYBOOK : CARL025K - AMER LIABILITY CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARL025K.
           05  CARL-REC-TYPE        PIC X(2).
           05  CARL-CARRIER-NO            PIC X(12).
           05  CARL-LIABILITY-REF         PIC X(12).
           05  CARL-COUNTRY-CODE          PIC X(2).
           05  CARL-BROKER-REF            PIC X(14).
           05  CARL-SURVEYOR-REF          PIC X(12).
           05  CARL-CONTACT-EMAIL         PIC X(80).
           05  CARL-STATUS-CODE           PIC X(3).
           05  CARL-CANCELLED-FLAG        PIC X.
           05  CARL-UPDATED-TS            PIC X(26).
           05  CARL-PERIL-CODE            PIC X(4).
           05  CARL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARL-FILLER          PIC X(24).
