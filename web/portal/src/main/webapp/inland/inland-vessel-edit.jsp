<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-vessel-edit: inland vessel for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Vessel" />
</jsp:include>
<div class="qnm-page qnm-inland-vessel">
  <h1>Inland Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Inland ref</th>
      <th>Reserve amount</th>
      <th>Port of loading</th>
      <th>Sum insured</th>
      <th>Port of discharge</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandVessel.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-vessel.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandVessel.priority == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandVessel.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-vessel.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandVessel.sumInsured == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandVessel.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${inlandVessel.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-vessel.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-vessel.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(inlandVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandVessel.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandVessel.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-vessel.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandVessel.reserveAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(inlandVessel.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${inlandVessel.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-vessel.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-vessel.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(inlandVessel.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(inlandVessel.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandVessel.portOfLoading == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandVessel.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandVessel.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-vessel.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandVessel.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandVessel.taxAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandVessel.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-vessel.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-vessel.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-vessel.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-vessel.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-vessel.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.vesselNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-vessel.vessel-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
