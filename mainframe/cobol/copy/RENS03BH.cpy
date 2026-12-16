      * ==================================================================
      * COPYBOOK : RENS03BH - IBERIA STORAGE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENS03BH.
           05  RENS-REC-TYPE        PIC X(2).
           05  RENS-RENEWAL-NO            PIC X(12).
           05  RENS-STORAGE-REF           PIC X(12).
           05  RENS-QUANTITY              PIC S9(9) COMP.
           05  RENS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENS-VOYAGE-REF            PIC X(16).
           05  RENS-BROKER-REF            PIC X(14).
           05  RENS-CURRENCY-CODE         PIC X(3).
           05  RENS-CREATED-BY            PIC X(12).
           05  RENS-EFFECTIVE-DATE        PIC 9(8).
           05  RENS-EFFECTIVE-DATE-R REDEFINES RENS-EFFECTIVE-DATE.
               10  RENS-YYYY  PIC 9(4).
               10  RENS-MM    PIC 99.
               10  RENS-DD    PIC 99.
           05  RENS-VESSEL-NAME           PIC X(40).
           05  RENS-PORT-OF-LOADING       PIC X(5).
           05  RENS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENS-PRIORITY              PIC S9(9) COMP.
           05  RENS-FILLER          PIC X(21).
