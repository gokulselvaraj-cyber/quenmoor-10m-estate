      * ==================================================================
      * COPYBOOK : BINH038G - IBERIA HULL BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINH038G.
           05  BINH-REC-TYPE        PIC X(2).
           05  BINH-BINDER-NO             PIC X(12).
           05  BINH-HULL-REF              PIC X(16).
           05  BINH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINH-BROKER-REF            PIC X(14).
           05  BINH-SURVEYOR-REF          PIC X(12).
           05  BINH-PORT-OF-DISCHARGE     PIC X(5).
           05  BINH-EFFECTIVE-DATE        PIC 9(8).
           05  BINH-EFFECTIVE-DATE-R REDEFINES BINH-EFFECTIVE-DATE.
               10  BINH-YYYY  PIC 9(4).
               10  BINH-MM    PIC 99.
               10  BINH-DD    PIC 99.
           05  BINH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINH-APPROVED-FLAG         PIC X.
           05  BINH-VOYAGE-REF            PIC X(16).
           05  BINH-STATUS-CODE           PIC X(3).
           05  BINH-REMARKS               PIC X(120).
           05  BINH-FILLER          PIC X(32).
