      * ==================================================================
      * COPYBOOK : CARF03G8 - GULF FLEET CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARF03G8.
           05  CARF-REC-TYPE        PIC X(2).
           05  CARF-CARRIER-NO            PIC X(12).
           05  CARF-FLEET-REF             PIC X(10).
           05  CARF-PRIORITY              PIC S9(9) COMP.
           05  CARF-TREATY-REF            PIC X(12).
           05  CARF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARF-QUANTITY              PIC S9(9) COMP.
           05  CARF-CREATED-TS            PIC X(26).
           05  CARF-CANCELLED-FLAG        PIC X.
           05  CARF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARF-FILLER          PIC X(24).
