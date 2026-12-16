      * ==================================================================
      * COPYBOOK : RENS00JH - STORAGE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENS00JH.
           05  RENS-REC-TYPE        PIC X(2).
           05  RENS-RENEWAL-NO            PIC X(12).
           05  RENS-STORAGE-REF           PIC X(10).
           05  RENS-PORT-OF-LOADING       PIC X(5).
           05  RENS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENS-UPDATED-TS            PIC X(26).
           05  RENS-VOYAGE-REF            PIC X(16).
           05  RENS-LINE-COUNT            PIC S9(9) COMP.
           05  RENS-TREATY-REF            PIC X(12).
           05  RENS-COUNTRY-CODE          PIC X(2).
           05  RENS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENS-CARGO-CLASS           PIC X(4).
           05  RENS-FILLER          PIC X(21).
