      * ==================================================================
      * COPYBOOK : PREL0025 - LIABILITY PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREL0025.
           05  PREL-REC-TYPE        PIC X(2).
           05  PREL-PREMIUM-NO            PIC X(12).
           05  PREL-LIABILITY-REF         PIC X(12).
           05  PREL-TREATY-REF            PIC X(12).
           05  PREL-PRIORITY              PIC S9(9) COMP.
           05  PREL-PORT-OF-LOADING       PIC X(5).
           05  PREL-VOYAGE-REF            PIC X(16).
           05  PREL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREL-CONTACT-EMAIL         PIC X(80).
           05  PREL-LINE-COUNT            PIC S9(9) COMP.
           05  PREL-CREATED-BY            PIC X(12).
           05  PREL-BROKER-REF            PIC X(14).
           05  PREL-CANCELLED-FLAG        PIC X.
           05  PREL-FILLER          PIC X(21).
