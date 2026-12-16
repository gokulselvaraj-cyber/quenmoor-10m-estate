      * ==================================================================
      * COPYBOOK : BINH04WG - LEVANT HULL BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINH04WG.
           05  BINH-REC-TYPE        PIC X(2).
           05  BINH-BINDER-NO             PIC X(12).
           05  BINH-HULL-REF              PIC X(10).
           05  BINH-PRIORITY              PIC S9(9) COMP.
           05  BINH-INSURED-NAME          PIC X(60).
           05  BINH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINH-VOYAGE-REF            PIC X(16).
           05  BINH-CONTACT-EMAIL         PIC X(80).
           05  BINH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINH-CREATED-BY            PIC X(12).
           05  BINH-QUANTITY              PIC S9(9) COMP.
           05  BINH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINH-LIEN-FLAG             PIC X.
           05  BINH-CARGO-CLASS           PIC X(4).
           05  BINH-FILLER          PIC X(32).
