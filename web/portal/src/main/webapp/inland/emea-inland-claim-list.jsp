<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-inland-claim-list: emea inland claim when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Inland Claim" />
</jsp:include>
<div class="qnm-page qnm-emea-inland-claim">
  <h1>Emea Inland Claim</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Claim no</th>
      <th>Inland ref</th>
      <th>Tax amount</th>
      <th>Line count</th>
      <th>Settlement date</th>
      <th>Vessel name</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaInlandClaimList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.claimNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="claimNo">Claim no</label>
    <input type="text" id="claimNo" name="claimNo" value="${fn:escapeXml(emeaInlandClaim.claimNo)}" />
    <span class="hint"><fmt:message key="hint.claim-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(emeaInlandClaim.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaInlandClaim.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaInlandClaim.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandClaim.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandClaim.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandClaim.sumInsured == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandClaim.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandClaim.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-claim.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaInlandClaim.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaInlandClaim.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-claim.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaInlandClaim.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${emeaInlandClaim.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-claim.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaInlandClaim.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${emeaInlandClaim.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-claim.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandClaim.settlementDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandClaim.settlementDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
