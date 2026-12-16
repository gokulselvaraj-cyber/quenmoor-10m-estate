      * ==================================================================
      * COPYBOOK : VOYP02GO - NORDIC PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP02GO.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(16).
           05  VOYP-APPROVED-FLAG         PIC X.
           05  VOYP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYP-CANCELLED-FLAG        PIC X.
           05  VOYP-LINE-COUNT            PIC S9(9) COMP.
           05  VOYP-PRIORITY              PIC S9(9) COMP.
           05  VOYP-SURVEYOR-REF          PIC X(12).
           05  VOYP-CARGO-CLASS           PIC X(4).
           05  VOYP-VOYAGE-REF            PIC X(16).
           05  VOYP-STATUS-CODE           PIC X(3).
           05  VOYP-CONTACT-EMAIL         PIC X(80).
           05  VOYP-REMARKS               PIC X(120).
           05  VOYP-CURRENCY-CODE         PIC X(3).
           05  VOYP-FILLER          PIC X(16).
