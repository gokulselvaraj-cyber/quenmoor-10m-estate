      * ==================================================================
      * COPYBOOK : VOYM06RO - NORDIC1MARINE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYM06RO.
           05  VOYM-REC-TYPE        PIC X(2).
           05  VOYM-VOYAGE-NO             PIC X(12).
           05  VOYM-MARINE-REF            PIC X(16).
           05  VOYM-CURRENCY-CODE         PIC X(3).
           05  VOYM-PERIL-CODE            PIC X(4).
           05  VOYM-LINE-COUNT            PIC S9(9) COMP.
           05  VOYM-REMARKS               PIC X(120).
           05  VOYM-VOYAGE-REF            PIC X(16).
           05  VOYM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYM-BROKER-REF            PIC X(14).
           05  VOYM-TREATY-REF            PIC X(12).
           05  VOYM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYM-EFFECTIVE-DATE        PIC 9(8).
           05  VOYM-EFFECTIVE-DATE-R REDEFINES VOYM-EFFECTIVE-DATE.
               10  VOYM-YYYY  PIC 9(4).
               10  VOYM-MM    PIC 99.
               10  VOYM-DD    PIC 99.
           05  VOYM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYM-CANCELLED-FLAG        PIC X.
           05  VOYM-FILLER          PIC X(28).
