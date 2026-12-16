<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-renewal-search: inland renewal for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Renewal" />
</jsp:include>
<div class="qnm-page qnm-inland-renewal">
  <h1>Inland Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Inland ref</th>
      <th>Deductible amount</th>
      <th>Remarks</th>
      <th>Peril code</th>
      <th>Broker ref</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandRenewal.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-renewal.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRenewal.inlandRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRenewal.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRenewal.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-renewal.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(inlandRenewal.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${inlandRenewal.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-renewal.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRenewal.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-renewal.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(inlandRenewal.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${inlandRenewal.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-renewal.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRenewal.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-renewal.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(inlandRenewal.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${inlandRenewal.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-renewal.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRenewal.renewalNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRenewal.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-renewal.tax-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
