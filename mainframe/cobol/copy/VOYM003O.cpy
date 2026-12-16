      * ==================================================================
      * COPYBOOK : VOYM003O - MARINE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYM003O.
           05  VOYM-REC-TYPE        PIC X(2).
           05  VOYM-VOYAGE-NO             PIC X(12).
           05  VOYM-MARINE-REF            PIC X(10).
           05  VOYM-LINE-COUNT            PIC S9(9) COMP.
           05  VOYM-COUNTRY-CODE          PIC X(2).
           05  VOYM-PRIORITY              PIC S9(9) COMP.
           05  VOYM-CARGO-CLASS           PIC X(4).
           05  VOYM-PERIL-CODE            PIC X(4).
           05  VOYM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYM-UPDATED-TS            PIC X(26).
           05  VOYM-TREATY-REF            PIC X(12).
           05  VOYM-CONTACT-EMAIL         PIC X(80).
           05  VOYM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYM-FILLER          PIC X(28).
