      * ==================================================================
      * COPYBOOK : SHII044M - BALTIC INLAND SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHII044M.
           05  SHII-REC-TYPE        PIC X(2).
           05  SHII-SHIPMENT-NO           PIC X(12).
           05  SHII-INLAND-REF            PIC X(12).
           05  SHII-LINE-COUNT            PIC S9(9) COMP.
           05  SHII-CONTACT-EMAIL         PIC X(80).
           05  SHII-PRIORITY              PIC S9(9) COMP.
           05  SHII-PORT-OF-LOADING       PIC X(5).
           05  SHII-TREATY-REF            PIC X(12).
           05  SHII-REMARKS               PIC X(120).
           05  SHII-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHII-LIEN-FLAG             PIC X.
           05  SHII-FILLER          PIC X(38).
