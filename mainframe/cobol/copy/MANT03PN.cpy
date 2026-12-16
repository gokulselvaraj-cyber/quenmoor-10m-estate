      * ==================================================================
      * COPYBOOK : MANT03PN - GULF TRANSIT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANT03PN.
           05  MANT-REC-TYPE        PIC X(2).
           05  MANT-MANIFEST-NO           PIC X(12).
           05  MANT-TRANSIT-REF           PIC X(16).
           05  MANT-SURVEYOR-REF          PIC X(12).
           05  MANT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANT-PORT-OF-DISCHARGE     PIC X(5).
           05  MANT-CREATED-BY            PIC X(12).
           05  MANT-REMARKS               PIC X(120).
           05  MANT-TREATY-REF            PIC X(12).
           05  MANT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANT-QUANTITY              PIC S9(9) COMP.
           05  MANT-BROKER-REF            PIC X(14).
           05  MANT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANT-APPROVED-FLAG         PIC X.
           05  MANT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANT-FILLER          PIC X(27).
