      * ==================================================================
      * COPYBOOK : QUOS003E - STORAGE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOS003E.
           05  QUOS-REC-TYPE        PIC X(2).
           05  QUOS-QUOTE-NO              PIC X(12).
           05  QUOS-STORAGE-REF           PIC X(10).
           05  QUOS-CREATED-TS            PIC X(26).
           05  QUOS-SURVEYOR-REF          PIC X(12).
           05  QUOS-APPROVED-FLAG         PIC X.
           05  QUOS-BROKER-REF            PIC X(14).
           05  QUOS-CREATED-BY            PIC X(12).
           05  QUOS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOS-LIEN-FLAG             PIC X.
           05  QUOS-FILLER          PIC X(18).
