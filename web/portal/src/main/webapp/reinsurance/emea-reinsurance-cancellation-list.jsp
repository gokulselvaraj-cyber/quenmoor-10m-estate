<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-reinsurance-cancellation-list: emea reinsurance cancellation once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Reinsurance Cancellation" />
</jsp:include>
<div class="qnm-page qnm-emea-reinsurance-cancellation">
  <h1>Emea Reinsurance Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Reinsurance ref</th>
      <th>Settlement date</th>
      <th>Tax amount</th>
      <th>Voyage ref</th>
      <th>Line count</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaReinsuranceCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaReinsuranceCancellation.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaReinsuranceCancellation.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${emeaReinsuranceCancellation.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-cancellation.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaReinsuranceCancellation.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(emeaReinsuranceCancellation.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${emeaReinsuranceCancellation.reinsuranceRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-cancellation.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceCancellation.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-cancellation.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceCancellation.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-cancellation.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceCancellation.grossAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceCancellation.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceCancellation.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-cancellation.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceCancellation.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-cancellation.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceCancellation.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-cancellation.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaReinsuranceCancellation.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${emeaReinsuranceCancellation.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-cancellation.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceCancellation.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-cancellation.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceCancellation.remarks == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceCancellation.remarks}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
