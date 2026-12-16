      * ==================================================================
      * COPYBOOK : BINS00LG - EMEA STORAGE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINS00LG.
           05  BINS-REC-TYPE        PIC X(2).
           05  BINS-BINDER-NO             PIC X(12).
           05  BINS-STORAGE-REF           PIC X(16).
           05  BINS-VOYAGE-REF            PIC X(16).
           05  BINS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINS-TREATY-REF            PIC X(12).
           05  BINS-APPROVED-FLAG         PIC X.
           05  BINS-CONTACT-EMAIL         PIC X(80).
           05  BINS-VESSEL-NAME           PIC X(40).
           05  BINS-INSURED-NAME          PIC X(60).
           05  BINS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINS-FILLER          PIC X(20).
