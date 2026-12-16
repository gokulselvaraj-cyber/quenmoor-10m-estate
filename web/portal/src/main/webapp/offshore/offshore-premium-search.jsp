<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-premium-search: offshore premium when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Premium" />
</jsp:include>
<div class="qnm-page qnm-offshore-premium">
  <h1>Offshore Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Offshore ref</th>
      <th>Status code</th>
      <th>Contact email</th>
      <th>Broker ref</th>
      <th>Gross amount</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshorePremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${offshorePremium.brokerRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePremium.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePremium.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-premium.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePremium.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-premium.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePremium.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-premium.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshorePremium.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshorePremium.quantity == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePremium.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePremium.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-premium.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePremium.settlementDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePremium.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshorePremium.grossAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePremium.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePremium.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-premium.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(offshorePremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <c:choose>
    <c:when test="${offshorePremium.contactEmail == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePremium.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshorePremium.brokerRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePremium.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshorePremium.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(offshorePremium.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${offshorePremium.premiumNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePremium.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-premium.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePremium.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-premium.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePremium.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-premium.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(offshorePremium.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshorePremium.quantity == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePremium.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshorePremium.settlementDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePremium.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePremium.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-premium.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePremium.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-premium.broker-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
