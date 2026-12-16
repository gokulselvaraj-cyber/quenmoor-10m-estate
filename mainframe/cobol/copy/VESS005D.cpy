      * ==================================================================
      * COPYBOOK : VESS005D - STORAGE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESS005D.
           05  VESS-REC-TYPE        PIC X(2).
           05  VESS-VESSEL-NO             PIC X(12).
           05  VESS-STORAGE-REF           PIC X(12).
           05  VESS-LINE-COUNT            PIC S9(9) COMP.
           05  VESS-CARGO-CLASS           PIC X(4).
           05  VESS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESS-VOYAGE-REF            PIC X(16).
           05  VESS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESS-COUNTRY-CODE          PIC X(2).
           05  VESS-PRIORITY              PIC S9(9) COMP.
           05  VESS-UPDATED-TS            PIC X(26).
           05  VESS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESS-LIEN-FLAG             PIC X.
           05  VESS-FILLER          PIC X(17).
