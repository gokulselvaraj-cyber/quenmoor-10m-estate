      * ==================================================================
      * COPYBOOK : BINH04CG - BALTIC HULL BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINH04CG.
           05  BINH-REC-TYPE        PIC X(2).
           05  BINH-BINDER-NO             PIC X(12).
           05  BINH-HULL-REF              PIC X(12).
           05  BINH-QUANTITY              PIC S9(9) COMP.
           05  BINH-CURRENCY-CODE         PIC X(3).
           05  BINH-LIEN-FLAG             PIC X.
           05  BINH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINH-STATUS-CODE           PIC X(3).
           05  BINH-SURVEYOR-REF          PIC X(12).
           05  BINH-COUNTRY-CODE          PIC X(2).
           05  BINH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINH-FILLER          PIC X(32).
