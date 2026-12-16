<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-container-detail: hull container for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Container" />
</jsp:include>
<div class="qnm-page qnm-hull-container">
  <h1>Hull Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Hull ref</th>
      <th>Quantity</th>
      <th>Contact email</th>
      <th>Vessel name</th>
      <th>Gross weight kg</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${hullContainer.contactEmail == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullContainer.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullContainer.vesselName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullContainer.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullContainer.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-container.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullContainer.contactEmail == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullContainer.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullContainer.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-container.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(hullContainer.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${hullContainer.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-container.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullContainer.portOfLoading == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullContainer.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullContainer.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullContainer.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-container.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(hullContainer.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${hullContainer.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-container.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullContainer.containerNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullContainer.containerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullContainer.containerNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-container.container-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(hullContainer.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${hullContainer.treatyRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullContainer.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(hullContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <c:choose>
    <c:when test="${hullContainer.portOfLoading == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullContainer.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullContainer.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-container.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullContainer.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-container.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(hullContainer.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${hullContainer.containerNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullContainer.containerNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-container.container-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullContainer.updatedTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullContainer.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(hullContainer.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(hullContainer.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullContainer.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
