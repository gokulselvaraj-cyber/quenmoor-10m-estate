<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-journal-edit: broker journal for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Journal" />
</jsp:include>
<div class="qnm-page qnm-broker-journal">
  <h1>Broker Journal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Journal no</th>
      <th>Broker ref</th>
      <th>Insured name</th>
      <th>Treaty ref</th>
      <th>Gross weight kg</th>
      <th>Lien flag</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerJournalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.journalNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerJournal.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerJournal.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerJournal.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerJournal.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerJournal.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerJournal.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(brokerJournal.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerJournal.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerJournal.insuredName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerJournal.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerJournal.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-journal.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(brokerJournal.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(brokerJournal.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerJournal.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerJournal.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerJournal.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-journal.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerJournal.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-journal.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerJournal.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerJournal.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerJournal.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerJournal.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-journal.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerJournal.journalNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-journal.journal-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerJournal.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-journal.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerJournal.journalNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-journal.journal-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerJournal.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerJournal.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerJournal.journalNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerJournal.journalNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerJournal.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-journal.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerJournal.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${brokerJournal.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-journal.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${brokerJournal.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-journal.cancelled-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
