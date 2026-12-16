      * ==================================================================
      * COPYBOOK : INSH041M - BALTIC HULL INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH041M.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSPECTION-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-STATUS-CODE           PIC X(3).
           05  INSH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSH-UPDATED-TS            PIC X(26).
           05  INSH-TREATY-REF            PIC X(12).
           05  INSH-PRIORITY              PIC S9(9) COMP.
           05  INSH-CANCELLED-FLAG        PIC X.
           05  INSH-BROKER-REF            PIC X(14).
           05  INSH-COUNTRY-CODE          PIC X(2).
           05  INSH-CARGO-CLASS           PIC X(4).
           05  INSH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSH-FILLER          PIC X(26).
