      * ==================================================================
      * COPYBOOK : EXPH01VX - AMER HULL EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPH01VX.
           05  EXPH-REC-TYPE        PIC X(2).
           05  EXPH-EXPOSURE-NO           PIC X(12).
           05  EXPH-HULL-REF              PIC X(16).
           05  EXPH-VESSEL-NAME           PIC X(40).
           05  EXPH-QUANTITY              PIC S9(9) COMP.
           05  EXPH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPH-CARGO-CLASS           PIC X(4).
           05  EXPH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPH-PRIORITY              PIC S9(9) COMP.
           05  EXPH-CREATED-TS            PIC X(26).
           05  EXPH-SURVEYOR-REF          PIC X(12).
           05  EXPH-UPDATED-TS            PIC X(26).
           05  EXPH-FILLER          PIC X(37).
