      * ==================================================================
      * COPYBOOK : QUOS053E - EMEA1STORAGE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOS053E.
           05  QUOS-REC-TYPE        PIC X(2).
           05  QUOS-QUOTE-NO              PIC X(12).
           05  QUOS-STORAGE-REF           PIC X(16).
           05  QUOS-VESSEL-NAME           PIC X(40).
           05  QUOS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOS-CREATED-TS            PIC X(26).
           05  QUOS-VOYAGE-REF            PIC X(16).
           05  QUOS-TREATY-REF            PIC X(12).
           05  QUOS-LIEN-FLAG             PIC X.
           05  QUOS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOS-PORT-OF-LOADING       PIC X(5).
           05  QUOS-SURVEYOR-REF          PIC X(12).
           05  QUOS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOS-FILLER          PIC X(18).
