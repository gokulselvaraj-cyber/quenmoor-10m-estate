<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-vessel-summary: inland vessel once the treaty year rolls over --%>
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
  <c:if test="${inlandVessel.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-vessel.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(inlandVessel.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(inlandVessel.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandVessel.vesselNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.vesselNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandVessel.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${inlandVessel.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-vessel.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-vessel.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-vessel.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-vessel.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-vessel.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-vessel.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-vessel.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandVessel.vesselNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.vesselNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandVessel.inlandRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandVessel.vesselNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.vesselNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandVessel.sumInsured == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandVessel.vesselNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.vesselNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandVessel.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-vessel.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-vessel.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(inlandVessel.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandVessel.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandVessel.taxAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandVessel.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandVessel.portOfDischarge == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandVessel.reserveAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandVessel.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandVessel.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-vessel.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVessel.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-vessel.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandVessel.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
