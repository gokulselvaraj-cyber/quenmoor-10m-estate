<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-referral-edit: offshore referral once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Referral" />
</jsp:include>
<div class="qnm-page qnm-offshore-referral">
  <h1>Offshore Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Offshore ref</th>
      <th>Gross weight kg</th>
      <th>Reserve amount</th>
      <th>Priority</th>
      <th>Updated ts</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${offshoreReferral.containerCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReferral.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReferral.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-referral.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReferral.referralNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-referral.referral-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReferral.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-referral.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReferral.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-referral.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReferral.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-referral.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReferral.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-referral.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreReferral.createdTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReferral.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreReferral.approvedFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReferral.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreReferral.referralNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReferral.referralNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreReferral.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReferral.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReferral.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-referral.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(offshoreReferral.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${offshoreReferral.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-referral.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(offshoreReferral.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreReferral.approvedFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReferral.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReferral.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-referral.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReferral.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-referral.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReferral.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-referral.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreReferral.expiryDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReferral.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReferral.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-referral.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreReferral.containerCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReferral.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreReferral.brokerRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReferral.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReferral.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-referral.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReferral.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-referral.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(offshoreReferral.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${offshoreReferral.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-referral.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(offshoreReferral.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(offshoreReferral.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreReferral.priority == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReferral.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReferral.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-referral.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(offshoreReferral.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
