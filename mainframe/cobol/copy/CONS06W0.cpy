      * ==================================================================
      * COPYBOOK : CONS06W0 - NORDIC1STORAGE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS06W0.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONDITION-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(12).
           05  CONS-PORT-OF-DISCHARGE     PIC X(5).
           05  CONS-LINE-COUNT            PIC S9(9) COMP.
           05  CONS-SURVEYOR-REF          PIC X(12).
           05  CONS-REMARKS               PIC X(120).
           05  CONS-VOYAGE-REF            PIC X(16).
           05  CONS-CANCELLED-FLAG        PIC X.
           05  CONS-TREATY-REF            PIC X(12).
           05  CONS-PRIORITY              PIC S9(9) COMP.
           05  CONS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONS-FILLER          PIC X(16).
