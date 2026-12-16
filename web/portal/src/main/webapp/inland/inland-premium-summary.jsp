<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-premium-summary: inland premium for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Premium" />
</jsp:include>
<div class="qnm-page qnm-inland-premium">
  <h1>Inland Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Inland ref</th>
      <th>Deductible amount</th>
      <th>Broker ref</th>
      <th>Effective date</th>
      <th>Currency code</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandPremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandPremium.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandPremium.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-premium.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(inlandPremium.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${inlandPremium.premiumNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPremium.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-premium.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(inlandPremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandPremium.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPremium.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandPremium.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-premium.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPremium.premiumNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandPremium.premiumNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPremium.premiumNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandPremium.currencyCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPremium.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(inlandPremium.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandPremium.brokerRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPremium.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandPremium.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandPremium.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPremium.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
