      * ==================================================================
      * COPYBOOK : RESP00H7 - PROJECT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESP00H7.
           05  RESP-REC-TYPE        PIC X(2).
           05  RESP-RESERVE-NO            PIC X(12).
           05  RESP-PROJECT-REF           PIC X(16).
           05  RESP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESP-CREATED-TS            PIC X(26).
           05  RESP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESP-QUANTITY              PIC S9(9) COMP.
           05  RESP-BROKER-REF            PIC X(14).
           05  RESP-VOYAGE-REF            PIC X(16).
           05  RESP-CANCELLED-FLAG        PIC X.
           05  RESP-EFFECTIVE-DATE        PIC 9(8).
           05  RESP-EFFECTIVE-DATE-R REDEFINES RESP-EFFECTIVE-DATE.
               10  RESP-YYYY  PIC 9(4).
               10  RESP-MM    PIC 99.
               10  RESP-DD    PIC 99.
           05  RESP-UPDATED-TS            PIC X(26).
           05  RESP-STATUS-CODE           PIC X(3).
           05  RESP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESP-LINE-COUNT            PIC S9(9) COMP.
           05  RESP-FILLER          PIC X(35).
