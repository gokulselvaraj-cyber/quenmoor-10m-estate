<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-peril-search: hull peril for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Peril" />
</jsp:include>
<div class="qnm-page qnm-hull-peril">
  <h1>Hull Peril</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Peril no</th>
      <th>Hull ref</th>
      <th>Container count</th>
      <th>Created ts</th>
      <th>Priority</th>
      <th>Quantity</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullPerilList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.perilNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullPeril.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-peril.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullPeril.vesselName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPeril.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullPeril.perilCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPeril.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPeril.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-peril.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(hullPeril.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(hullPeril.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${hullPeril.taxAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPeril.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPeril.perilNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-peril.peril-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(hullPeril.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullPeril.taxAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPeril.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullPeril.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${hullPeril.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-peril.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullPeril.vesselName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPeril.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPeril.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-peril.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${hullPeril.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-peril.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullPeril.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-peril.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${hullPeril.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-peril.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullPeril.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullPeril.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullPeril.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-peril.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullPeril.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${hullPeril.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-peril.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${hullPeril.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-peril.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullPeril.insuredName == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPeril.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullPeril.hullRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPeril.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullPeril.voyageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPeril.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPeril.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-peril.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullPeril.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullPeril.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-peril.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullPeril.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${hullPeril.quantity == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPeril.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullPeril.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${hullPeril.createdTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPeril.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPeril.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-peril.priority.notice" />
    </div>
  </c:if>
  <c:if test="${hullPeril.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-peril.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullPeril.voyageRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPeril.voyageRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
