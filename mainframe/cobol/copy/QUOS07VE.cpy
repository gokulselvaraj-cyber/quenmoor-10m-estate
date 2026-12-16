      * ==================================================================
      * COPYBOOK : QUOS07VE - GULF1STORAGE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOS07VE.
           05  QUOS-REC-TYPE        PIC X(2).
           05  QUOS-QUOTE-NO              PIC X(12).
           05  QUOS-STORAGE-REF           PIC X(10).
           05  QUOS-LINE-COUNT            PIC S9(9) COMP.
           05  QUOS-UPDATED-TS            PIC X(26).
           05  QUOS-CANCELLED-FLAG        PIC X.
           05  QUOS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOS-REMARKS               PIC X(120).
           05  QUOS-CREATED-TS            PIC X(26).
           05  QUOS-LIEN-FLAG             PIC X.
           05  QUOS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOS-STATUS-CODE           PIC X(3).
           05  QUOS-FILLER          PIC X(18).
