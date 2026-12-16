      * ==================================================================
      * COPYBOOK : BINS029G - NORDIC STORAGE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINS029G.
           05  BINS-REC-TYPE        PIC X(2).
           05  BINS-BINDER-NO             PIC X(12).
           05  BINS-STORAGE-REF           PIC X(12).
           05  BINS-CANCELLED-FLAG        PIC X.
           05  BINS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINS-VOYAGE-REF            PIC X(16).
           05  BINS-LINE-COUNT            PIC S9(9) COMP.
           05  BINS-BROKER-REF            PIC X(14).
           05  BINS-CURRENCY-CODE         PIC X(3).
           05  BINS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINS-PORT-OF-LOADING       PIC X(5).
           05  BINS-TREATY-REF            PIC X(12).
           05  BINS-APPROVED-FLAG         PIC X.
           05  BINS-FILLER          PIC X(20).
