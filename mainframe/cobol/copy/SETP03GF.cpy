      * ==================================================================
      * COPYBOOK : SETP03GF - GULF PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP03GF.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(16).
           05  SETP-UPDATED-TS            PIC X(26).
           05  SETP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETP-SURVEYOR-REF          PIC X(12).
           05  SETP-COUNTRY-CODE          PIC X(2).
           05  SETP-INSURED-NAME          PIC X(60).
           05  SETP-LIEN-FLAG             PIC X.
           05  SETP-STATUS-CODE           PIC X(3).
           05  SETP-BROKER-REF            PIC X(14).
           05  SETP-VOYAGE-REF            PIC X(16).
           05  SETP-PERIL-CODE            PIC X(4).
           05  SETP-QUANTITY              PIC S9(9) COMP.
           05  SETP-CREATED-TS            PIC X(26).
           05  SETP-FILLER          PIC X(31).
