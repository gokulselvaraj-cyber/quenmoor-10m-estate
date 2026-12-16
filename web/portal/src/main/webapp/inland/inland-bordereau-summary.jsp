<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-bordereau-summary: inland bordereau for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Bordereau" />
</jsp:include>
<div class="qnm-page qnm-inland-bordereau">
  <h1>Inland Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Inland ref</th>
      <th>Gross amount</th>
      <th>Created ts</th>
      <th>Sum insured</th>
      <th>Voyage ref</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandBordereau.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-bordereau.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandBordereau.grossAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandBordereau.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${inlandBordereau.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-bordereau.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandBordereau.inlandRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandBordereau.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-bordereau.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(inlandBordereau.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandBordereau.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${inlandBordereau.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-bordereau.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandBordereau.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandBordereau.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-bordereau.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${inlandBordereau.bordereauNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandBordereau.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(inlandBordereau.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${inlandBordereau.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-bordereau.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandBordereau.voyageRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandBordereau.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-bordereau.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandBordereau.taxAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandBordereau.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandBordereau.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${inlandBordereau.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-bordereau.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(inlandBordereau.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${inlandBordereau.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-bordereau.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandBordereau.reserveAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandBordereau.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandBordereau.vesselName == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandBordereau.createdBy == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandBordereau.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-bordereau.voyage-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
