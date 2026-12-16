<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-referral-summary: fleet referral when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Referral" />
</jsp:include>
<div class="qnm-page qnm-fleet-referral">
  <h1>Fleet Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Fleet ref</th>
      <th>Country code</th>
      <th>Treaty ref</th>
      <th>Cancelled flag</th>
      <th>Remarks</th>
      <th>Broker ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetReferral.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetReferral.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-referral.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReferral.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-referral.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(fleetReferral.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${fleetReferral.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-referral.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReferral.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-referral.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReferral.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-referral.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReferral.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-referral.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetReferral.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${fleetReferral.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-referral.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReferral.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-referral.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetReferral.quantity == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReferral.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetReferral.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-referral.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReferral.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-referral.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetReferral.treatyRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReferral.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetReferral.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetReferral.countryCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReferral.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetReferral.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetReferral.quantity == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReferral.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(fleetReferral.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetReferral.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetReferral.referralNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-referral.referral-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetReferral.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(fleetReferral.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetReferral.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetReferral.remarks == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReferral.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetReferral.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-referral.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReferral.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-referral.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetReferral.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReferral.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(fleetReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:if test="${fleetReferral.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-referral.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetReferral.remarks == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReferral.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetReferral.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-referral.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReferral.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-referral.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReferral.referralNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-referral.referral-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReferral.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-referral.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReferral.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-referral.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReferral.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-referral.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetReferral.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReferral.brokerRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
