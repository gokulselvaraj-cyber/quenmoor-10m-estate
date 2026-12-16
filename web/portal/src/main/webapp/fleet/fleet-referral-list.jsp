<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-referral-list: fleet referral for sanction screening --%>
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
  <c:if test="${fleetReferral.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-referral.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetReferral.remarks == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReferral.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetReferral.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-referral.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(fleetReferral.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${fleetReferral.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-referral.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetReferral.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetReferral.fleetRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReferral.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetReferral.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-referral.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(fleetReferral.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(fleetReferral.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(fleetReferral.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetReferral.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(fleetReferral.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
