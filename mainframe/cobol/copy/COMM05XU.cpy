      * ==================================================================
      * COPYBOOK : COMM05XU - APAC1MARINE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMM05XU.
           05  COMM-REC-TYPE        PIC X(2).
           05  COMM-COMMISSION-NO         PIC X(12).
           05  COMM-MARINE-REF            PIC X(10).
           05  COMM-SURVEYOR-REF          PIC X(12).
           05  COMM-LIEN-FLAG             PIC X.
           05  COMM-PRIORITY              PIC S9(9) COMP.
           05  COMM-PORT-OF-LOADING       PIC X(5).
           05  COMM-UPDATED-TS            PIC X(26).
           05  COMM-INSURED-NAME          PIC X(60).
           05  COMM-BROKER-REF            PIC X(14).
           05  COMM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMM-FILLER          PIC X(34).
