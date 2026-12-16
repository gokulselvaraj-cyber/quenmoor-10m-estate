<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-adjuster-summary: reinsurance adjuster so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Adjuster" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-adjuster">
  <h1>Reinsurance Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Reinsurance ref</th>
      <th>Created by</th>
      <th>Broker ref</th>
      <th>Line count</th>
      <th>Tax amount</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceAdjuster.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-adjuster.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(reinsuranceAdjuster.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${reinsuranceAdjuster.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-adjuster.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceAdjuster.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-adjuster.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceAdjuster.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-adjuster.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceAdjuster.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-adjuster.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceAdjuster.createdTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAdjuster.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(reinsuranceAdjuster.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
