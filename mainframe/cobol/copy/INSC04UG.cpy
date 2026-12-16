      * ==================================================================
      * COPYBOOK : INSC04UG - LEVANT CARGO INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC04UG.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSTALMENT-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-CREATED-TS            PIC X(26).
           05  INSC-STATUS-CODE           PIC X(3).
           05  INSC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSC-VOYAGE-REF            PIC X(16).
           05  INSC-PRIORITY              PIC S9(9) COMP.
           05  INSC-TREATY-REF            PIC X(12).
           05  INSC-SURVEYOR-REF          PIC X(12).
           05  INSC-PORT-OF-LOADING       PIC X(5).
           05  INSC-COUNTRY-CODE          PIC X(2).
           05  INSC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSC-FILLER          PIC X(32).
