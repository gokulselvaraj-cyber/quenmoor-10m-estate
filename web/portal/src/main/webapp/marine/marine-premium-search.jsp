<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-premium-search: marine premium so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Premium" />
</jsp:include>
<div class="qnm-page qnm-marine-premium">
  <h1>Marine Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Marine ref</th>
      <th>Port of discharge</th>
      <th>Gross amount</th>
      <th>Lien flag</th>
      <th>Surveyor ref</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marinePremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marinePremium.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-premium.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePremium.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePremium.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(marinePremium.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${marinePremium.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-premium.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.premiumNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePremium.createdBy == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePremium.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePremium.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-premium.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(marinePremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(marinePremium.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(marinePremium.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${marinePremium.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-premium.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-premium.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePremium.surveyorRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePremium.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(marinePremium.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marinePremium.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${marinePremium.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-premium.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(marinePremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <c:if test="${marinePremium.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marinePremium.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${marinePremium.lienFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePremium.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePremium.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePremium.surveyorRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePremium.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marinePremium.createdBy == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePremium.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePremium.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-premium.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.premiumNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-premium.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(marinePremium.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(marinePremium.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marinePremium.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
