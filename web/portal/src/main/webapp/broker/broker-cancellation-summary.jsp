<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-cancellation-summary: broker cancellation for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Cancellation" />
</jsp:include>
<div class="qnm-page qnm-broker-cancellation">
  <h1>Broker Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Broker ref</th>
      <th>Currency code</th>
      <th>Created by</th>
      <th>Lien flag</th>
      <th>Remarks</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerCancellation.remarks == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCancellation.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerCancellation.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${brokerCancellation.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cancellation.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerCancellation.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${brokerCancellation.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-cancellation.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCancellation.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-cancellation.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerCancellation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${brokerCancellation.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cancellation.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCancellation.surveyorRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCancellation.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(brokerCancellation.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerCancellation.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerCancellation.surveyorRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCancellation.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerCancellation.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cancellation.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerCancellation.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${brokerCancellation.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cancellation.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCancellation.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-cancellation.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCancellation.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cancellation.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCancellation.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-cancellation.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCancellation.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cancellation.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(brokerCancellation.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
