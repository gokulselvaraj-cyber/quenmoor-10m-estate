<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-vessel-detail: transit vessel for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Vessel" />
</jsp:include>
<div class="qnm-page qnm-transit-vessel">
  <h1>Transit Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Transit ref</th>
      <th>Effective date</th>
      <th>Country code</th>
      <th>Peril code</th>
      <th>Reserve amount</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(transitVessel.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(transitVessel.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(transitVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <c:if test="${transitVessel.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-vessel.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitVessel.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-vessel.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(transitVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <c:choose>
    <c:when test="${transitVessel.vesselNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVessel.vesselNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitVessel.createdTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVessel.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(transitVessel.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${transitVessel.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-vessel.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(transitVessel.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${transitVessel.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-vessel.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${transitVessel.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-vessel.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitVessel.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitVessel.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-vessel.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(transitVessel.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${transitVessel.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-vessel.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(transitVessel.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${transitVessel.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-vessel.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitVessel.contactEmail == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVessel.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitVessel.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-vessel.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitVessel.vesselNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitVessel.reserveAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVessel.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitVessel.contactEmail == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVessel.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitVessel.vesselNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitVessel.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-vessel.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(transitVessel.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${transitVessel.vesselNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitVessel.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-vessel.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${transitVessel.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-vessel.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitVessel.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-vessel.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitVessel.cancelledFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVessel.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitVessel.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVessel.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitVessel.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-vessel.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitVessel.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-vessel.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitVessel.transitRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitVessel.transitRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
