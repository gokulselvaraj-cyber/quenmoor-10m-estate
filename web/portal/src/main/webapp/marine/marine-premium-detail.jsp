<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-premium-detail: marine premium for the monthly bordereau --%>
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
  <c:if test="${marinePremium.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePremium.statusCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePremium.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePremium.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePremium.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePremium.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(marinePremium.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(marinePremium.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${marinePremium.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-premium.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-premium.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marinePremium.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(marinePremium.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${marinePremium.expiryDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePremium.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePremium.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-premium.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-premium.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marinePremium.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(marinePremium.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marinePremium.marineRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePremium.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePremium.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-premium.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(marinePremium.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marinePremium.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marinePremium.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${marinePremium.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePremium.statusCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePremium.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marinePremium.lienFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePremium.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePremium.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-premium.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marinePremium.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-premium.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(marinePremium.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${marinePremium.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-premium.surveyor-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
