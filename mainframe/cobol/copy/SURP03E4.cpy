      * ==================================================================
      * COPYBOOK : SURP03E4 - GULF PROJECT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURP03E4.
           05  SURP-REC-TYPE        PIC X(2).
           05  SURP-SURVEYOR-NO           PIC X(12).
           05  SURP-PROJECT-REF           PIC X(12).
           05  SURP-PORT-OF-DISCHARGE     PIC X(5).
           05  SURP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURP-APPROVED-FLAG         PIC X.
           05  SURP-SETTLEMENT-DATE       PIC 9(8).
           05  SURP-SETTLEMENT-DATE-R REDEFINES SURP-SETTLEMENT-DATE.
               10  SURP-YYYY  PIC 9(4).
               10  SURP-MM    PIC 99.
               10  SURP-DD    PIC 99.
           05  SURP-VOYAGE-REF            PIC X(16).
           05  SURP-CREATED-BY            PIC X(12).
           05  SURP-PORT-OF-LOADING       PIC X(5).
           05  SURP-INSURED-NAME          PIC X(60).
           05  SURP-TREATY-REF            PIC X(12).
           05  SURP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURP-FILLER          PIC X(20).
