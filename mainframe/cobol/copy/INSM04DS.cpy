      * ==================================================================
      * COPYBOOK : INSM04DS - BALTIC MARINE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM04DS.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSTALMENT-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(12).
           05  INSM-LIEN-FLAG             PIC X.
           05  INSM-APPROVED-FLAG         PIC X.
           05  INSM-SURVEYOR-REF          PIC X(12).
           05  INSM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSM-CURRENCY-CODE         PIC X(3).
           05  INSM-PORT-OF-LOADING       PIC X(5).
           05  INSM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSM-EFFECTIVE-DATE        PIC 9(8).
           05  INSM-EFFECTIVE-DATE-R REDEFINES INSM-EFFECTIVE-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-PORT-OF-DISCHARGE     PIC X(5).
           05  INSM-TREATY-REF            PIC X(12).
           05  INSM-CREATED-BY            PIC X(12).
           05  INSM-FILLER          PIC X(32).
