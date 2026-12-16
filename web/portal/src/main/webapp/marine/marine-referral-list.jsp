<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-referral-list: marine referral when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Referral" />
</jsp:include>
<div class="qnm-page qnm-marine-referral">
  <h1>Marine Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Marine ref</th>
      <th>Treaty ref</th>
      <th>Rate pct</th>
      <th>Lien flag</th>
      <th>Sum insured</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineReferral.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-referral.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineReferral.expiryDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReferral.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReferral.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-referral.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineReferral.ratePct == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReferral.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReferral.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-referral.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(marineReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:if test="${marineReferral.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-referral.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineReferral.lienFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReferral.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineReferral.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineReferral.treatyRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReferral.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReferral.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-referral.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineReferral.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-referral.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineReferral.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-referral.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineReferral.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-referral.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(marineReferral.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${marineReferral.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-referral.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineReferral.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-referral.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(marineReferral.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${marineReferral.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-referral.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(marineReferral.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${marineReferral.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-referral.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineReferral.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-referral.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineReferral.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-referral.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineReferral.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineReferral.referralNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-referral.referral-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineReferral.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineReferral.statusCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReferral.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReferral.referralNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-referral.referral-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineReferral.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-referral.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineReferral.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-referral.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${marineReferral.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-referral.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineReferral.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(marineReferral.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineReferral.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineReferral.ratePct == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReferral.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReferral.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-referral.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineReferral.treatyRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReferral.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReferral.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-referral.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineReferral.treatyRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReferral.treatyRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
