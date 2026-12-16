      * ==================================================================
      * COPYBOOK : SLIO05VH - APAC1OFFSHORE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIO05VH.
           05  SLIO-REC-TYPE        PIC X(2).
           05  SLIO-SLIP-NO               PIC X(12).
           05  SLIO-OFFSHORE-REF          PIC X(12).
           05  SLIO-VOYAGE-REF            PIC X(16).
           05  SLIO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIO-PERIL-CODE            PIC X(4).
           05  SLIO-CONTACT-EMAIL         PIC X(80).
           05  SLIO-STATUS-CODE           PIC X(3).
           05  SLIO-LINE-COUNT            PIC S9(9) COMP.
           05  SLIO-SURVEYOR-REF          PIC X(12).
           05  SLIO-APPROVED-FLAG         PIC X.
           05  SLIO-FILLER          PIC X(21).
