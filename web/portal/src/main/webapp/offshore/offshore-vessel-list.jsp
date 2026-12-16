<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-vessel-list: offshore vessel for the nightly close --%>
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
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreVessel.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(offshoreVessel.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreVessel.updatedTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreVessel.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-vessel.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreVessel.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-vessel.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreVessel.offshoreRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreVessel.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreVessel.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-vessel.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreVessel.vesselNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreVessel.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-vessel.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(offshoreVessel.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${offshoreVessel.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-vessel.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreVessel.perilCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreVessel.offshoreRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-vessel.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(offshoreVessel.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreVessel.offshoreRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreVessel.vesselNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreVessel.approvedFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreVessel.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreVessel.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-vessel.created-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
