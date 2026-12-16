<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-vessel-summary: hull vessel ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Vessel" />
</jsp:include>
<div class="qnm-page qnm-hull-vessel">
  <h1>Hull Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Hull ref</th>
      <th>Rate pct</th>
      <th>Gross weight kg</th>
      <th>Created by</th>
      <th>Cancelled flag</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullVessel.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-vessel.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullVessel.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-vessel.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullVessel.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${hullVessel.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-vessel.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullVessel.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-vessel.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullVessel.grossWeightKg == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVessel.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullVessel.brokerRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVessel.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullVessel.vesselNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVessel.vesselNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(hullVessel.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${hullVessel.voyageRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVessel.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullVessel.brokerRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVessel.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullVessel.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-vessel.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(hullVessel.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullVessel.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullVessel.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-vessel.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullVessel.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullVessel.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(hullVessel.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${hullVessel.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-vessel.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullVessel.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-vessel.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullVessel.ratePct == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVessel.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullVessel.lienFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVessel.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullVessel.vesselNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullVessel.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-vessel.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullVessel.ratePct == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVessel.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullVessel.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-vessel.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${hullVessel.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-vessel.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullVessel.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-vessel.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullVessel.createdBy == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVessel.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullVessel.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(hullVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(hullVessel.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullVessel.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVessel.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullVessel.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-vessel.created-by.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
