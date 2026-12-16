      * ==================================================================
      * COPYBOOK : BINH06KG - AMER1HULL BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINH06KG.
           05  BINH-REC-TYPE        PIC X(2).
           05  BINH-BINDER-NO             PIC X(12).
           05  BINH-HULL-REF              PIC X(10).
           05  BINH-PERIL-CODE            PIC X(4).
           05  BINH-CANCELLED-FLAG        PIC X.
           05  BINH-BROKER-REF            PIC X(14).
           05  BINH-STATUS-CODE           PIC X(3).
           05  BINH-COUNTRY-CODE          PIC X(2).
           05  BINH-INSURED-NAME          PIC X(60).
           05  BINH-TREATY-REF            PIC X(12).
           05  BINH-REMARKS               PIC X(120).
           05  BINH-CARGO-CLASS           PIC X(4).
           05  BINH-UPDATED-TS            PIC X(26).
           05  BINH-APPROVED-FLAG         PIC X.
           05  BINH-PRIORITY              PIC S9(9) COMP.
           05  BINH-FILLER          PIC X(32).
