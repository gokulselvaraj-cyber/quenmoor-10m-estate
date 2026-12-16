      * ==================================================================
      * COPYBOOK : BINH03SG - GULF HULL BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINH03SG.
           05  BINH-REC-TYPE        PIC X(2).
           05  BINH-BINDER-NO             PIC X(12).
           05  BINH-HULL-REF              PIC X(12).
           05  BINH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINH-PERIL-CODE            PIC X(4).
           05  BINH-LINE-COUNT            PIC S9(9) COMP.
           05  BINH-CREATED-TS            PIC X(26).
           05  BINH-PRIORITY              PIC S9(9) COMP.
           05  BINH-QUANTITY              PIC S9(9) COMP.
           05  BINH-LIEN-FLAG             PIC X.
           05  BINH-VOYAGE-REF            PIC X(16).
           05  BINH-CONTACT-EMAIL         PIC X(80).
           05  BINH-FILLER          PIC X(32).
