<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-commission-summary: inland commission when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Commission" />
</jsp:include>
<div class="qnm-page qnm-inland-commission">
  <h1>Inland Commission</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Commission no</th>
      <th>Inland ref</th>
      <th>Voyage ref</th>
      <th>Expiry date</th>
      <th>Remarks</th>
      <th>Lien flag</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandCommissionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.commissionNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandCommission.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-commission.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCommission.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-commission.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCommission.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-commission.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCommission.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-commission.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCommission.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-commission.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCommission.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCommission.vesselName == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="commissionNo">Commission no</label>
    <input type="text" id="commissionNo" name="commissionNo" value="${fn:escapeXml(inlandCommission.commissionNo)}" />
    <span class="hint"><fmt:message key="hint.commission-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCommission.vesselName == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCommission.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-commission.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCommission.commissionNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-commission.commission-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCommission.commissionNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.commissionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCommission.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-commission.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(inlandCommission.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandCommission.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${inlandCommission.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-commission.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(inlandCommission.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCommission.priority == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCommission.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-commission.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCommission.lienFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCommission.reserveAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCommission.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-commission.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCommission.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-commission.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCommission.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-commission.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(inlandCommission.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${inlandCommission.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-commission.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandCommission.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${inlandCommission.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-commission.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCommission.expiryDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCommission.vesselName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCommission.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-commission.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCommission.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-commission.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCommission.settlementDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCommission.lienFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCommission.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(inlandCommission.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${inlandCommission.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-commission.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(inlandCommission.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
