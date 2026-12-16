<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-adjuster-search: fleet adjuster for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Adjuster" />
</jsp:include>
<div class="qnm-page qnm-fleet-adjuster">
  <h1>Fleet Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Fleet ref</th>
      <th>Lien flag</th>
      <th>Gross amount</th>
      <th>Reserve amount</th>
      <th>Treaty ref</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(fleetAdjuster.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(fleetAdjuster.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetAdjuster.voyageRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAdjuster.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetAdjuster.reserveAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAdjuster.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAdjuster.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-adjuster.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetAdjuster.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetAdjuster.fleetRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAdjuster.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(fleetAdjuster.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${fleetAdjuster.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-adjuster.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAdjuster.voyageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAdjuster.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAdjuster.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-adjuster.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAdjuster.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-adjuster.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAdjuster.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-adjuster.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAdjuster.surveyorRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAdjuster.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="adjusterNo">Adjuster no</label>
    <input type="text" id="adjusterNo" name="adjusterNo" value="${fn:escapeXml(fleetAdjuster.adjusterNo)}" />
    <span class="hint"><fmt:message key="hint.adjuster-no" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetAdjuster.lienFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAdjuster.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(fleetAdjuster.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(fleetAdjuster.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${fleetAdjuster.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-adjuster.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAdjuster.treatyRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAdjuster.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetAdjuster.fleetRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAdjuster.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAdjuster.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-adjuster.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetAdjuster.treatyRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAdjuster.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(fleetAdjuster.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="adjusterNo">Adjuster no</label>
    <input type="text" id="adjusterNo" name="adjusterNo" value="${fn:escapeXml(fleetAdjuster.adjusterNo)}" />
    <span class="hint"><fmt:message key="hint.adjuster-no" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetAdjuster.createdTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAdjuster.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(fleetAdjuster.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(fleetAdjuster.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetAdjuster.approvedFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAdjuster.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAdjuster.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-adjuster.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="adjusterNo">Adjuster no</label>
    <input type="text" id="adjusterNo" name="adjusterNo" value="${fn:escapeXml(fleetAdjuster.adjusterNo)}" />
    <span class="hint"><fmt:message key="hint.adjuster-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(fleetAdjuster.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${fleetAdjuster.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-adjuster.approved-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
