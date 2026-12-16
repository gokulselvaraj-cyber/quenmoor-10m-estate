      * ==================================================================
      * COPYBOOK : CESS06KJ - AMER1STORAGE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESS06KJ.
           05  CESS-REC-TYPE        PIC X(2).
           05  CESS-CESSION-NO            PIC X(12).
           05  CESS-STORAGE-REF           PIC X(12).
           05  CESS-CURRENCY-CODE         PIC X(3).
           05  CESS-APPROVED-FLAG         PIC X.
           05  CESS-SURVEYOR-REF          PIC X(12).
           05  CESS-STATUS-CODE           PIC X(3).
           05  CESS-UPDATED-TS            PIC X(26).
           05  CESS-CANCELLED-FLAG        PIC X.
           05  CESS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESS-VESSEL-NAME           PIC X(40).
           05  CESS-FILLER          PIC X(35).
