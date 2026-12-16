      * ==================================================================
      * COPYBOOK : SURL03FS - GULF LIABILITY SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURL03FS.
           05  SURL-REC-TYPE        PIC X(2).
           05  SURL-SURVEYOR-NO           PIC X(12).
           05  SURL-LIABILITY-REF         PIC X(16).
           05  SURL-LINE-COUNT            PIC S9(9) COMP.
           05  SURL-APPROVED-FLAG         PIC X.
           05  SURL-CREATED-TS            PIC X(26).
           05  SURL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURL-STATUS-CODE           PIC X(3).
           05  SURL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURL-VOYAGE-REF            PIC X(16).
           05  SURL-COUNTRY-CODE          PIC X(2).
           05  SURL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURL-FILLER          PIC X(32).
