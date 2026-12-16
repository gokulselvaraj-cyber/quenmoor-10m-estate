<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-vessel-edit: offshore vessel for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Vessel" />
</jsp:include>
<div class="qnm-page qnm-offshore-vessel">
  <h1>Offshore Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Offshore ref</th>
      <th>Created by</th>
      <th>Approved flag</th>
      <th>Settlement date</th>
      <th>Peril code</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreVessel.vesselNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreVessel.createdBy == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreVessel.updatedTs == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshoreVessel.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${offshoreVessel.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-vessel.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(offshoreVessel.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${offshoreVessel.offshoreRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-vessel.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreVessel.offshoreRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-vessel.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(offshoreVessel.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreVessel.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(offshoreVessel.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${offshoreVessel.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-vessel.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreVessel.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-vessel.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreVessel.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-vessel.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreVessel.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-vessel.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreVessel.deductibleAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreVessel.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-vessel.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreVessel.createdTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreVessel.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-vessel.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreVessel.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-vessel.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreVessel.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreVessel.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-vessel.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreVessel.voyageRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreVessel.updatedTs == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreVessel.createdBy == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreVessel.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-vessel.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(offshoreVessel.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${offshoreVessel.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-vessel.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreVessel.voyageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.voyageRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
