      * ==================================================================
      * COPYBOOK : BINH024G - AMER HULL BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINH024G.
           05  BINH-REC-TYPE        PIC X(2).
           05  BINH-BINDER-NO             PIC X(12).
           05  BINH-HULL-REF              PIC X(10).
           05  BINH-LINE-COUNT            PIC S9(9) COMP.
           05  BINH-PERIL-CODE            PIC X(4).
           05  BINH-CURRENCY-CODE         PIC X(3).
           05  BINH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINH-APPROVED-FLAG         PIC X.
           05  BINH-PORT-OF-LOADING       PIC X(5).
           05  BINH-INSURED-NAME          PIC X(60).
           05  BINH-TREATY-REF            PIC X(12).
           05  BINH-VOYAGE-REF            PIC X(16).
           05  BINH-STATUS-CODE           PIC X(3).
           05  BINH-FILLER          PIC X(32).
