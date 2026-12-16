      * ==================================================================
      * COPYBOOK : MANI04MZ - LEVANT INLAND MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANI04MZ.
           05  MANI-REC-TYPE        PIC X(2).
           05  MANI-MANIFEST-NO           PIC X(12).
           05  MANI-INLAND-REF            PIC X(10).
           05  MANI-PRIORITY              PIC S9(9) COMP.
           05  MANI-BROKER-REF            PIC X(14).
           05  MANI-VOYAGE-REF            PIC X(16).
           05  MANI-TREATY-REF            PIC X(12).
           05  MANI-PORT-OF-DISCHARGE     PIC X(5).
           05  MANI-PORT-OF-LOADING       PIC X(5).
           05  MANI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANI-LINE-COUNT            PIC S9(9) COMP.
           05  MANI-FILLER          PIC X(27).
