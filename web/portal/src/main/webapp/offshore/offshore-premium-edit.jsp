<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-premium-edit: offshore premium when the surveyor report arrives --%>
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
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(offshorePremium.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(offshorePremium.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${offshorePremium.brokerRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePremium.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePremium.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-premium.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePremium.statusCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePremium.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePremium.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-premium.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePremium.effectiveDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePremium.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePremium.offshoreRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-premium.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshorePremium.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(offshorePremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <c:if test="${offshorePremium.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-premium.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePremium.contactEmail == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePremium.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(offshorePremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
